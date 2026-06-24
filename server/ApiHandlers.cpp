#include "ApiHandlers.h"
#include "JsonBuilder.h"
#include "../ds/StringPtrArray.h"
#include "../ds/IntArray.h"
#include "../ds/ProblemPtrArray.h"
#include "../domain/Problem.h"
#include "../domain/ContestSession.h"
#include <ctime>

// Local helper: formats a problem ID into buf as a minimal-width digit string.
// E.g. 5 -> "5", 12 -> "12", 123 -> "123".
static void formatPidDigits(int pid, char *buf) {
    int i = 0;
    if (pid >= 100) buf[i++] = '0' + (pid / 100) % 10;
    if (pid >= 10)  buf[i++] = '0' + (pid / 10) % 10;
    buf[i++] = '0' + pid % 10;
    buf[i] = '\0';
}

// Trampoline pattern: Router stores C-style function pointers, but our handlers
// are member functions that need a 'this' pointer. Each trampoline is a static
// function that casts the void* context back to ApiHandlers* and dispatches.
static void trampRegister(HttpRequest &r, HttpResponse &s, void *c);
static void trampVerify(HttpRequest &r, HttpResponse &s, void *c);
static void trampLogin(HttpRequest &r, HttpResponse &s, void *c);
static void trampLogout(HttpRequest &r, HttpResponse &s, void *c);
static void trampDeleteReq(HttpRequest &r, HttpResponse &s, void *c);
static void trampAccountConfirm(HttpRequest &r, HttpResponse &s, void *c);
static void trampProfile(HttpRequest &r, HttpResponse &s, void *c);
static void trampProblems(HttpRequest &r, HttpResponse &s, void *c);
static void trampProblemById(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestStart(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestStatus(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestTime(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestProblems(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestSubmit(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestSave(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestEnd(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestKeep(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestDiscard(HttpRequest &r, HttpResponse &s, void *c);
static void trampContestHistory(HttpRequest &r, HttpResponse &s, void *c);
static void trampPracticeSubmit(HttpRequest &r, HttpResponse &s, void *c);
static void trampSolutions(HttpRequest &r, HttpResponse &s, void *c);
static void trampSolutionById(HttpRequest &r, HttpResponse &s, void *c);

// --- Constructor ---
ApiHandlers::ApiHandlers(UserManager *u, ContestManager *c, ProblemBank *b,
                         EvaluationEngine *e, PersistenceManager *p, Volume *v)
    : um(u), cm(c), bank(b), eval(e), pm(p), volume(v) {}

void ApiHandlers::registerAll(Router *r) {
    if (!r) return;
    r->addRoute("POST", "/api/auth/register", trampRegister);
    r->addRoute("POST", "/api/auth/verify", trampVerify);
    r->addRoute("POST", "/api/auth/login", trampLogin);
    r->addRoute("POST", "/api/auth/logout", trampLogout);
    r->addRoute("POST", "/api/auth/delete-request", trampDeleteReq);
    r->addRoute("POST", "/api/auth/account-confirm", trampAccountConfirm);
    r->addRoute("GET", "/api/user/profile", trampProfile);
    r->addRoute("GET", "/api/problems", trampProblems);
    r->addRoute("GET", "/api/problems/:id", trampProblemById);
    r->addRoute("POST", "/api/contest/start", trampContestStart);
    r->addRoute("GET", "/api/contest/status", trampContestStatus);
    r->addRoute("GET", "/api/contest/time", trampContestTime);
    r->addRoute("GET", "/api/contest/problems", trampContestProblems);
    r->addRoute("POST", "/api/contest/submit", trampContestSubmit);
    r->addRoute("POST", "/api/contest/save", trampContestSave);
    r->addRoute("POST", "/api/contest/end", trampContestEnd);
    r->addRoute("POST", "/api/contest/keep", trampContestKeep);
    r->addRoute("POST", "/api/contest/discard", trampContestDiscard);
    r->addRoute("GET", "/api/contest/history", trampContestHistory);
    r->addRoute("POST", "/api/practice/submit", trampPracticeSubmit);
    r->addRoute("GET", "/api/solutions", trampSolutions);
    r->addRoute("GET", "/api/solutions/:problem_id", trampSolutionById);
}

// check session cookie
bool ApiHandlers::authenticate(HttpRequest &req, HttpResponse &res, MyString &outUsername) {
    MyString session;
    if (!req.getCookie("session", session)) {
        JsonBuilder jb;
        jb.addString("error", "not_logged_in");
        jb.addString("message", "No session cookie");
        res.sendJson(401, jb.finalize());
        return false;
    }
    if (!um->getUserBySession(session.cstr(), outUsername)) {
        JsonBuilder jb;
        jb.addString("error", "not_logged_in");
        jb.addString("message", "Invalid session");
        res.sendJson(401, jb.finalize());
        return false;
    }
    return true;
}

bool ApiHandlers::authenticateVerified(HttpRequest &req, HttpResponse &res, MyString &outUsername) {
    if (!authenticate(req, res, outUsername)) return false;
    AppUser *app = um->getAppUser(outUsername.cstr());
    if (!app || !app->getIsVerified()) {
        JsonBuilder jb;
        jb.addString("error", "not_verified");
        jb.addString("message", "Account not verified");
        res.sendJson(403, jb.finalize());
        return false;
    }
    return true;
}

// handle user registration
void ApiHandlers::handleRegister(HttpRequest &req, HttpResponse &res) {
    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *username = 0, *email = 0, *password = 0;
    fields.get("username", username);
    fields.get("email", email);
    fields.get("password", password);

    if (!username || !email || !password) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (username) delete username;
        if (email) delete email;
        if (password) delete password;
        return;
    }

    MyString uname(username->cstr());
    MyString token;
    RegisterResult result = um->registerUser(username->cstr(), email->cstr(),
                                             password->cstr(), token);
    delete username; delete email; delete password;

    if (result == REG_OK) {
        JsonBuilder jb;
        jb.addString("username", uname.cstr());
        jb.addString("verification_token", token.cstr());
        jb.addString("message", "Account created. Check your email for the verification code.");
        res.sendJson(201, jb.finalize());
    } else if (result == USERNAME_TAKEN) {
        JsonBuilder jb;
        jb.addString("error", "username_taken");
        jb.addString("message", "Username already exists");
        res.sendJson(409, jb.finalize());
    } else if (result == INVALID_USERNAME) {
        JsonBuilder jb;
        jb.addString("error", "invalid_username");
        jb.addString("message", "Invalid username");
        res.sendJson(400, jb.finalize());
    } else if (result == INVALID_EMAIL) {
        JsonBuilder jb;
        jb.addString("error", "invalid_email");
        jb.addString("message", "Invalid email");
        res.sendJson(400, jb.finalize());
    } else if (result == WEAK_PASSWORD) {
        JsonBuilder jb;
        jb.addString("error", "weak_password");
        jb.addString("message", "Password too weak");
        res.sendJson(400, jb.finalize());
    } else {
        JsonBuilder jb;
        jb.addString("error", "io_error");
        jb.addString("message", "Server error");
        res.sendJson(500, jb.finalize());
    }
}

void ApiHandlers::handleVerify(HttpRequest &req, HttpResponse &res) {
    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *username = 0, *token = 0;
    fields.get("username", username);
    fields.get("token", token);

    if (!username || !token) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (username) delete username;
        if (token) delete token;
        return;
    }

    AppUser *app = um->getAppUser(username->cstr());
    if (!app) {
        JsonBuilder jb;
        jb.addString("error", "no_such_user");
        jb.addString("message", "User not found");
        res.sendJson(404, jb.finalize());
        delete username; delete token;
        return;
    }
    if (app->getIsVerified()) {
        JsonBuilder jb;
        jb.addString("error", "already_verified");
        jb.addString("message", "Already verified");
        res.sendJson(409, jb.finalize());
        delete username; delete token;
        return;
    }

    bool ok = um->verifyEmail(username->cstr(), token->cstr());
    delete username; delete token;

    if (ok) {
        res.sendJson(200, "{\"status\":\"verified\"}");
    } else {
        JsonBuilder jb;
        jb.addString("error", "wrong_token");
        jb.addString("message", "Invalid token");
        res.sendJson(400, jb.finalize());
    }
}

void ApiHandlers::handleLogin(HttpRequest &req, HttpResponse &res) {
    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *username = 0, *password = 0;
    fields.get("username", username);
    fields.get("password", password);

    if (!username || !password) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (username) delete username;
        if (password) delete password;
        return;
    }

    MyString sessionToken;
    LoginResult result = um->login(username->cstr(), password->cstr(), sessionToken);

    if (result == LOGIN_OK) {
        res.setCookie("session", sessionToken.cstr()); // set cookie for frontend
        AppUser *app = um->getAppUser(username->cstr());
        JsonBuilder jb;
        jb.addString("username", username->cstr());
        jb.addBool("verified", app ? app->getIsVerified() : false);
        res.sendJson(200, jb.finalize());
    } else if (result == NO_SUCH_USER) {
        JsonBuilder jb;
        jb.addString("error", "no_such_user");
        jb.addString("message", "User not found");
        res.sendJson(404, jb.finalize());
    } else if (result == WRONG_PASSWORD) {
        JsonBuilder jb;
        jb.addString("error", "wrong_password");
        jb.addString("message", "Incorrect password");
        res.sendJson(401, jb.finalize());
    } else if (result == NOT_VERIFIED) {
        JsonBuilder jb;
        jb.addString("error", "not_verified");
        jb.addString("message", "Account not verified");
        res.sendJson(403, jb.finalize());
    }

    delete username; delete password;
}

void ApiHandlers::handleLogout(HttpRequest &req, HttpResponse &res) {
    MyString session;
    if (!req.getCookie("session", session)) {
        JsonBuilder jb;
        jb.addString("error", "not_logged_in");
        jb.addString("message", "No session");
        res.sendJson(401, jb.finalize());
        return;
    }
    um->logout(session.cstr());
    res.clearCookie("session");
    res.sendJson(200, "{\"status\":\"logged_out\"}");
}

void ApiHandlers::handleDeleteRequest(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticate(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *password = 0;
    fields.get("password", password);
    if (!password) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Password required");
        res.sendJson(400, jb.finalize());
        return;
    }

    if (!um->verifyPassword(username.cstr(), password->cstr())) {
        delete password;
        JsonBuilder jb;
        jb.addString("error", "wrong_password");
        jb.addString("message", "Incorrect password");
        res.sendJson(401, jb.finalize());
        return;
    }
    delete password;

    MyString confirmToken;
    if (um->requestAccountDeletion(username.cstr(), confirmToken)) {
        JsonBuilder jb;
        jb.addString("confirm_token", confirmToken.cstr());
        res.sendJson(200, jb.finalize());
    } else {
        JsonBuilder jb;
        jb.addString("error", "io_error");
        jb.addString("message", "Failed");
        res.sendJson(500, jb.finalize());
    }
}

void ApiHandlers::handleAccountConfirm(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticate(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *password = 0, *confirmToken = 0;
    fields.get("password", password);
    fields.get("confirm_token", confirmToken);

    if (!password || !confirmToken) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (password) delete password;
        if (confirmToken) delete confirmToken;
        return;
    }

    bool ok = um->confirmAccountDeletion(username.cstr(), password->cstr(), confirmToken->cstr());
    delete password; delete confirmToken;

    if (ok) {
        res.clearCookie("session");
        res.sendJson(200, "{\"status\":\"deleted\"}");
    } else {
        JsonBuilder jb;
        jb.addString("error", "invalid_confirm_token");
        jb.addString("message", "Wrong password or token");
        res.sendJson(401, jb.finalize());
    }
}

// --- User ---
void ApiHandlers::handleProfile(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticate(req, res, username)) return;

    AppUser *app = um->getAppUser(username.cstr());
    if (!app) {
        JsonBuilder jb;
        jb.addString("error", "no_such_user");
        jb.addString("message", "User not found");
        res.sendJson(404, jb.finalize());
        return;
    }

    JsonBuilder jb;
    jb.addString("username", username.cstr());
    jb.addString("email", app->getEmail());
    jb.addBool("verified", app->getIsVerified());
    res.sendJson(200, jb.finalize());
}

// --- Problems ---
void ApiHandlers::handleProblems(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    MyString diffStr;
    ProblemPtrArray probs;

    if (req.getQueryParam("difficulty", diffStr)) {
        int d = diffStr.toInt();
        if (d >= 1 && d <= 5) bank->getByDifficulty(d, probs);
        else bank->getAll(probs);
    } else {
        bank->getAll(probs);
    }

    MyString arrJson("[");
    for (int i = 0; i < probs.size(); i++) {
        if (i > 0) arrJson.appendChar(',');
        JsonBuilder item;
        item.addInt("id", probs.get(i)->getId());
        item.addString("title", probs.get(i)->getTitle());
        item.addInt("difficulty", probs.get(i)->getDifficulty());
        arrJson.append(item.finalize());
    }
    arrJson.appendChar(']');

    JsonBuilder jb;
    jb.addRaw("problems", arrJson.cstr());
    jb.addInt("count", probs.size());
    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleProblemById(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    MyString idStr;
    req.getQueryParam("id", idStr);
    int id = idStr.toInt();

    Problem *p = bank->getById(id);
    if (!p) {
        JsonBuilder jb;
        jb.addString("error", "no_such_problem");
        jb.addString("message", "Problem not found");
        res.sendJson(404, jb.finalize());
        return;
    }

    JsonBuilder jb;
    jb.addInt("id", p->getId());
    jb.addString("title", p->getTitle());
    jb.addString("description", p->getDescription());
    jb.addInt("difficulty", p->getDifficulty());
    jb.addString("function_signature", p->getFunctionSignature());
    jb.addString("return_type", p->getReturnType());
    jb.addInt("test_count", p->getTestCaseCount());
    res.sendJson(200, jb.finalize());
}

// --- Contest ---
void ApiHandlers::handleContestStart(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *groupStr = 0;
    fields.get("group", groupStr);
    if (!groupStr || groupStr->length() != 1) {
        JsonBuilder jb;
        jb.addString("error", "invalid_group");
        jb.addString("message", "Group must be A, B, or C");
        res.sendJson(400, jb.finalize());
        if (groupStr) delete groupStr;
        return;
    }

    char group = groupStr->cstr()[0];
    delete groupStr;

    MyString sessionId;
    StartResult sr = cm->startContest(username.cstr(), group, sessionId);

    // contest created succesfully
    if (sr == START_OK) {
        Contest *c = cm->getActive(username.cstr());
        ContestSession *sess = c ? c->getSession() : 0;
        JsonBuilder jb;
        jb.addString("session_id", sessionId.cstr());
        char gBuf[2]; gBuf[0] = group; gBuf[1] = '\0';
        jb.addString("group", gBuf);
        if (sess) {
            jb.addInt("problem_count", sess->getProblemCount());
            MyString arr("[");
            const IntArray &pids = sess->getProblemIds();
            for (int i = 0; i < pids.size(); i++) {
                if (i > 0) arr.appendChar(',');
                arr.appendInt(pids.get(i));
            }
            arr.appendChar(']');
            jb.addRaw("problem_ids", arr.cstr());
            jb.addInt("time_limit_seconds", sess->getTimeLimitSeconds());
            jb.addLong("start_epoch", sess->getStartEpoch());
        }
        res.sendJson(201, jb.finalize());
    } else if (sr == ALREADY_ACTIVE) {
        JsonBuilder jb;
        jb.addString("error", "already_active");
        jb.addString("message", "Contest already in progress");
        res.sendJson(409, jb.finalize());
    } else {
        JsonBuilder jb;
        jb.addString("error", "invalid_group");
        jb.addString("message", "Group must be A, B, or C");
        res.sendJson(400, jb.finalize());
    }
}

void ApiHandlers::handleContestStatus(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    Contest *c = cm->getActive(username.cstr());
    if (!c || !c->getSession()) {
        res.sendJson(200, "{\"active\":false}");
        return;
    }

    ContestSession *sess = c->getSession();
    if (sess->getRemainingSeconds() <= 0) {
        ContestResult expired;
        cm->endContest(username.cstr(), expired);
        res.sendJson(200, "{\"active\":false,\"expired\":true}");
        return;
    }

    JsonBuilder jb;
    jb.addBool("active", true);
    jb.addString("session_id", sess->getSessionId());
    char gBuf[2]; gBuf[0] = sess->getGroupLabel(); gBuf[1] = '\0';
    jb.addString("group", gBuf);
    jb.addInt("problem_count", sess->getProblemCount());

    MyString pidsArr("[");
    const IntArray &pids = sess->getProblemIds();
    for (int i = 0; i < pids.size(); i++) {
        if (i > 0) pidsArr.appendChar(',');
        pidsArr.appendInt(pids.get(i));
    }
    pidsArr.appendChar(']');
    jb.addRaw("problem_ids", pidsArr.cstr());

    MyString solvedArr("[");
    MyString wrongArr("[");
    for (int i = 0; i < sess->getProblemCount(); i++) {
        if (i > 0) { solvedArr.appendChar(','); wrongArr.appendChar(','); }
        solvedArr.append(sess->isProblemSolved(i) ? "true" : "false");
        wrongArr.appendInt(sess->getWrongAttempts(i));
    }
    solvedArr.appendChar(']');
    wrongArr.appendChar(']');
    jb.addRaw("solved", solvedArr.cstr());
    jb.addRaw("wrong_attempts", wrongArr.cstr());
    jb.addLong("remaining_seconds", sess->getRemainingSeconds());

    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleContestTime(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    Contest *c = cm->getActive(username.cstr());
    if (!c || !c->getSession()) {
        res.sendJson(200, "{\"remaining_seconds\":0,\"active\":false}");
        return;
    }

    ContestSession *sess = c->getSession();
    if (sess->getRemainingSeconds() <= 0) {
        ContestResult expired;
        cm->endContest(username.cstr(), expired);
        res.sendJson(200, "{\"remaining_seconds\":0,\"active\":false}");
        return;
    }

    JsonBuilder jb;
    jb.addString("session_id", sess->getSessionId());
    jb.addLong("remaining_seconds", sess->getRemainingSeconds());
    jb.addBool("active", true);
    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleContestProblems(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    Contest *c = cm->getActive(username.cstr());
    if (!c || !c->getSession()) {
        JsonBuilder jb;
        jb.addString("error", "no_active_session");
        jb.addString("message", "No active contest");
        res.sendJson(404, jb.finalize());
        return;
    }

    ContestSession *sess = c->getSession();
    JsonBuilder jb;
    jb.addString("session_id", sess->getSessionId());
    char gBuf[2]; gBuf[0] = sess->getGroupLabel(); gBuf[1] = '\0';
    jb.addString("group", gBuf);

    MyString arr("[");
    const IntArray &pids = sess->getProblemIds();
    int pCount = 0;
    for (int i = 0; i < pids.size(); i++) {
        Problem *p = bank->getById(pids.get(i));
        if (!p) continue;
        if (pCount > 0) arr.appendChar(',');
        pCount++;
        JsonBuilder item;
        item.addInt("id", p->getId());
        item.addString("title", p->getTitle());
        item.addString("description", p->getDescription());
        item.addInt("difficulty", p->getDifficulty());
        item.addString("function_signature", p->getFunctionSignature());
        item.addString("return_type", p->getReturnType());
        item.addInt("test_count", p->getTestCaseCount());
        item.addString("current_code", sess->getCurrentCode(i) ? sess->getCurrentCode(i) : "");
        item.addBool("solved", sess->isProblemSolved(i));
        item.addInt("wrong_attempts", sess->getWrongAttempts(i));
        arr.append(item.finalize());
    }
    arr.appendChar(']');
    jb.addRaw("problems", arr.cstr());
    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleContestSubmit(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    Contest *c = cm->getActive(username.cstr());
    if (!c || !c->getSession()) {
        JsonBuilder jb;
        jb.addString("error", "no_active_session");
        jb.addString("message", "No active contest");
        res.sendJson(404, jb.finalize());
        return;
    }

    ContestSession *sess = c->getSession();
    if (sess->getRemainingSeconds() <= 0) {
        JsonBuilder jb;
        jb.addString("error", "contest_ended");
        jb.addString("message", "Time is up");
        res.sendJson(400, jb.finalize()); // times up
        return;
    }

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *pidStr = 0, *codeStr = 0;
    fields.get("problem_id", pidStr);
    fields.get("code", codeStr);

    if (!pidStr || !codeStr) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (pidStr) delete pidStr;
        if (codeStr) delete codeStr;
        return;
    }

    int problemId = pidStr->toInt();
    int idx = sess->findProblemIndex(problemId);
    if (idx < 0) {
        JsonBuilder jb;
        jb.addString("error", "problem_not_in_session");
        jb.addString("message", "Problem not in contest");
        res.sendJson(400, jb.finalize());
        delete pidStr; delete codeStr;
        return;
    }

    // run evaluation
    Submission sub(problemId, codeStr->cstr(), sess->getWrongAttempts(idx) + 1);
    c->submit(problemId, codeStr->cstr(), sub);
    delete pidStr; delete codeStr;

    JsonBuilder jb;
    jb.addString("verdict", sub.getVerdict());
    jb.addInt("attempt_number", sub.getAttemptNumber());

    if (MyString(sub.getVerdict()).equals("AC")) {
        // check if user solved ALL problems
        bool allSolved = true;
        for (int i = 0; i < sess->getProblemCount(); i++) {
            if (!sess->isProblemSolved(i)) { allSolved = false; break; }
        }
        jb.addBool("all_solved", allSolved);
    } else if (MyString(sub.getVerdict()).equals("WA")) {
        const char *fi = sub.getFailedTestInput();
        const char *fe = sub.getFailedTestExpected();
        const char *fa = sub.getFailedTestActual();
        JsonBuilder ftb;
        ftb.addString("input", fi ? fi : "");
        ftb.addString("expected", fe ? fe : "");
        ftb.addString("actual", fa ? fa : "");
        jb.addRaw("failed_test", ftb.finalize());
    } else if (MyString(sub.getVerdict()).equals("CE")) {
        jb.addString("compiler_output", sub.getCompilerOutput());
    } else if (MyString(sub.getVerdict()).equals("TLE")) {
        jb.addInt("limit_seconds", 5);
    }

    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleContestSave(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    Contest *c = cm->getActive(username.cstr());
    if (!c || !c->getSession()) {
        JsonBuilder jb;
        jb.addString("error", "no_active_session");
        jb.addString("message", "No active contest");
        res.sendJson(404, jb.finalize());
        return;
    }

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *elapsedStr = 0;
    fields.get("elapsed_seconds", elapsedStr);
    if (elapsedStr) {
        long long elapsed = elapsedStr->toLong();
        ContestSession *sess = c->getSession();
        int limit = sess->getTimeLimitSeconds();
        if (elapsed < 0) elapsed = 0;
        if (elapsed > limit) elapsed = limit;
        sess->setElapsedSeconds(elapsed);
        delete elapsedStr;
    }

    // save code: accepts {problem_id, code} or {pid_as_key: code}
    ContestSession *sess = c->getSession();
    MyString *pidField = 0, *codeField = 0;
    fields.get("problem_id", pidField);
    fields.get("code", codeField);

    if (pidField && codeField) {
        int pid = pidField->toInt();
        int idx = sess->findProblemIndex(pid);
        if (idx >= 0) {
            sess->setCurrentCode(idx, codeField->cstr());
            c->saveCurrentCode(pid, codeField->cstr());
        }
        delete pidField; delete codeField;
    } else {
        if (pidField) delete pidField;
        if (codeField) delete codeField;
        const IntArray &pids = sess->getProblemIds();
        for (int i = 0; i < pids.size(); i++) {
            char pidKey[8];
            int pid = pids.get(i);
            int ki = 0;
            if (pid >= 100) pidKey[ki++] = '0' + (pid / 100) % 10;
            if (pid >= 10) pidKey[ki++] = '0' + (pid / 10) % 10;
            pidKey[ki++] = '0' + pid % 10;
            pidKey[ki] = '\0';

            MyString *code = 0;
            if (fields.get(pidKey, code) && code) {
                sess->setCurrentCode(i, code->cstr());
                c->saveCurrentCode(pid, code->cstr());
                delete code;
            }
        }
    }

    c->saveState();
    res.sendJson(200, "{\"status\":\"saved\"}");
}

void ApiHandlers::handleContestEnd(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    ContestResult result;
    if (!cm->endContest(username.cstr(), result)) {
        JsonBuilder jb;
        jb.addString("error", "no_active_session");
        jb.addString("message", "No active contest");
        res.sendJson(404, jb.finalize());
        return;
    }

    JsonBuilder jb;
    jb.addString("session_id", result.getSessionId());
    jb.addInt("total_score", result.getTotalScore());
    jb.addInt("problems_solved", result.getProblemsSolved());
    jb.addInt("problem_count", result.getProblemCount());
    jb.addInt("total_wrong_attempts", result.getTotalWrongAttempts());
    jb.addLong("minutes_elapsed", result.getMinutesElapsed());

    MyString perArr("[");
    const IntArray &pids = result.getProblemIds();
    for (int i = 0; i < pids.size(); i++) {
        if (i > 0) perArr.appendChar(',');
        JsonBuilder item;
        item.addInt("problem_id", pids.get(i));
        item.addBool("solved", result.getPerProblemScore(i) > 0);
        item.addInt("wrong", result.getPerProblemWrong(i));
        item.addInt("score", result.getPerProblemScore(i));
        perArr.append(item.finalize());
    }
    perArr.appendChar(']');
    jb.addRaw("per_problem", perArr.cstr());

    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleContestKeep(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *sessionId = 0;
    fields.get("session_id", sessionId);
    if (!sessionId) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing session_id");
        res.sendJson(400, jb.finalize());
        return;
    }

    bool ok = cm->keepCode(username.cstr(), sessionId->cstr());
    delete sessionId;

    if (ok) res.sendJson(200, "{\"status\":\"kept\"}");
    else {
        JsonBuilder jb;
        jb.addString("error", "no_such_session");
        jb.addString("message", "Session not found");
        res.sendJson(404, jb.finalize());
    }
}

void ApiHandlers::handleContestDiscard(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *sessionId = 0;
    fields.get("session_id", sessionId);
    if (!sessionId) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing session_id");
        res.sendJson(400, jb.finalize());
        return;
    }

    bool ok = cm->discardCode(username.cstr(), sessionId->cstr());
    delete sessionId;

    if (ok) res.sendJson(200, "{\"status\":\"discarded\"}");
    else {
        JsonBuilder jb;
        jb.addString("error", "no_such_session");
        jb.addString("message", "Session not found");
        res.sendJson(404, jb.finalize());
    }
}

void ApiHandlers::handleContestHistory(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    ResultPtrArray results;
    cm->getHistory(username.cstr(), results);

    MyString arr("[");
    for (int i = 0; i < results.size(); i++) {
        if (i > 0) arr.appendChar(',');
        ContestResult *r = results.get(i);
        JsonBuilder item;
        item.addString("session_id", r->getSessionId());
        char gBuf[2]; gBuf[0] = r->getGroupLabel(); gBuf[1] = '\0';
        item.addString("group", gBuf);
        item.addInt("total_score", r->getTotalScore());
        item.addInt("problems_solved", r->getProblemsSolved());
        item.addInt("problem_count", r->getProblemCount());
        item.addLong("minutes_elapsed", r->getMinutesElapsed());
        item.addLong("end_epoch", r->getEndEpoch());

        MyString perArr("[");
        const IntArray &pids = r->getProblemIds();
        for (int j = 0; j < pids.size(); j++) {
            if (j > 0) perArr.appendChar(',');
            JsonBuilder pi;
            pi.addInt("problem_id", pids.get(j));
            pi.addBool("solved", r->getPerProblemScore(j) > 0);
            pi.addInt("wrong", r->getPerProblemWrong(j));
            pi.addInt("score", r->getPerProblemScore(j));
            perArr.append(pi.finalize());
        }
        perArr.appendChar(']');
        item.addRaw("per_problem", perArr.cstr());
        arr.append(item.finalize());
        delete r;
    }
    arr.appendChar(']');

    JsonBuilder jb;
    jb.addRaw("history", arr.cstr());
    jb.addInt("count", results.size());
    res.sendJson(200, jb.finalize());
}

// practice mode - no time limit
void ApiHandlers::handlePracticeSubmit(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    StringMap fields;
    if (!req.getBodyAsJson(fields)) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Invalid JSON");
        res.sendJson(400, jb.finalize());
        return;
    }

    MyString *pidStr = 0, *codeStr = 0;
    fields.get("problem_id", pidStr);
    fields.get("code", codeStr);

    if (!pidStr || !codeStr) {
        JsonBuilder jb;
        jb.addString("error", "bad_request");
        jb.addString("message", "Missing fields");
        res.sendJson(400, jb.finalize());
        if (pidStr) delete pidStr;
        if (codeStr) delete codeStr;
        return;
    }

    int problemId = pidStr->toInt();
    Problem *prob = bank->getById(problemId);
    if (!prob) {
        JsonBuilder jb;
        jb.addString("error", "no_such_problem");
        jb.addString("message", "Problem not found");
        res.sendJson(404, jb.finalize());
        delete pidStr; delete codeStr;
        return;
    }

    // save code to VFS
    MyString codePath("/users/");
    codePath.append(username.cstr());
    codePath.append("/practice/p");
    char pidBuf[8];
    formatPidDigits(problemId, pidBuf);
    codePath.append(pidBuf);
    codePath.append(".cpp");
    pm->writeFile(codePath.cstr(), codeStr->cstr(), pm->getSuperUser());

    Submission sub(problemId, codeStr->cstr(), 1);
    eval->evaluate(prob, codeStr->cstr(), sub);
    delete pidStr; delete codeStr;

    JsonBuilder jb;
    jb.addString("verdict", sub.getVerdict());
    jb.addBool("saved", true);

    if (MyString(sub.getVerdict()).equals("WA")) {
        JsonBuilder ftb;
        ftb.addString("input", sub.getFailedTestInput() ? sub.getFailedTestInput() : "");
        ftb.addString("expected", sub.getFailedTestExpected() ? sub.getFailedTestExpected() : "");
        ftb.addString("actual", sub.getFailedTestActual() ? sub.getFailedTestActual() : "");
        jb.addRaw("failed_test", ftb.finalize());
    } else if (MyString(sub.getVerdict()).equals("CE")) {
        jb.addString("compiler_output", sub.getCompilerOutput());
    }

    res.sendJson(200, jb.finalize());
}

// --- Solutions ---
void ApiHandlers::handleSolutions(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    // get all saved practice solutions for user
    MyString pracArr("[");
    MyString pracDir("/users/");
    pracDir.append(username.cstr());
    pracDir.append("/practice");

    StringPtrArray pracFiles;
    pm->listChildren(pracDir.cstr(), pracFiles);
    int pracCount = 0;
    for (int i = 0; i < pracFiles.size(); i++) {
        const char *fname = pracFiles.get(i)->cstr();
        // parse problem id from filename like p001.cpp
        if (fname[0] == 'p') {
            int pid = 0;
            int j = 1;
            while (fname[j] >= '0' && fname[j] <= '9') {
                pid = pid * 10 + (fname[j] - '0');
                j++;
            }
            Problem *p = bank->getById(pid);
            if (p) {
                if (pracCount > 0) pracArr.appendChar(',');
                JsonBuilder item;
                item.addInt("problem_id", pid);
                item.addString("problem_title", p->getTitle());
                item.addLong("last_modified", (long long)time(0));
                pracArr.append(item.finalize());
                pracCount++;
            }
        }
        delete pracFiles.get(i);
    }
    pracArr.appendChar(']');

    // saved contests
    MyString savedArr("[");
    MyString savedDir("/users/");
    savedDir.append(username.cstr());
    savedDir.append("/saved_code");

    StringPtrArray savedDirs;
    pm->listChildren(savedDir.cstr(), savedDirs);
    int savedCount = 0;
    for (int i = 0; i < savedDirs.size(); i++) {
        if (savedCount > 0) savedArr.appendChar(',');
        JsonBuilder item;
        item.addString("session_id", savedDirs.get(i)->cstr());
        item.addString("group", "");
        item.addRaw("problem_ids", "[]");
        item.addLong("kept_at", (long long)time(0));
        savedArr.append(item.finalize());
        savedCount++;
        delete savedDirs.get(i);
    }
    savedArr.appendChar(']');

    JsonBuilder jb;
    jb.addRaw("practice", pracArr.cstr());
    jb.addRaw("saved_contests", savedArr.cstr());
    res.sendJson(200, jb.finalize());
}

void ApiHandlers::handleSolutionById(HttpRequest &req, HttpResponse &res) {
    MyString username;
    if (!authenticateVerified(req, res, username)) return;

    MyString pidStr;
    req.getQueryParam("problem_id", pidStr);
    int pid = pidStr.toInt();

    MyString sessionId;
    bool fromContest = req.getQueryParam("session_id", sessionId);

    MyString codePath("/users/");
    codePath.append(username.cstr());
    if (fromContest) {
        codePath.append("/saved_code/");
        codePath.append(sessionId.cstr());
        codePath.append("/p");
    } else {
        codePath.append("/practice/p");
    }

    char pidBuf[8];
    formatPidDigits(pid, pidBuf);
    codePath.append(pidBuf);
    codePath.append(".cpp");

    MyString code;
    if (!pm->readFile(codePath.cstr(), code)) {
        JsonBuilder jb;
        jb.addString("error", "no_solution");
        jb.addString("message", "No solution found");
        res.sendJson(404, jb.finalize());
        return;
    }

    JsonBuilder jb;
    jb.addInt("problem_id", pid);
    jb.addString("code", code.cstr());
    jb.addLong("last_modified", (long long)time(0));
    res.sendJson(200, jb.finalize());
}

// --- Trampoline definitions ---
static void trampRegister(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleRegister(r, s); }
static void trampVerify(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleVerify(r, s); }
static void trampLogin(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleLogin(r, s); }
static void trampLogout(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleLogout(r, s); }
static void trampDeleteReq(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleDeleteRequest(r, s); }
static void trampAccountConfirm(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleAccountConfirm(r, s); }
static void trampProfile(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleProfile(r, s); }
static void trampProblems(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleProblems(r, s); }
static void trampProblemById(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleProblemById(r, s); }
static void trampContestStart(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestStart(r, s); }
static void trampContestStatus(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestStatus(r, s); }
static void trampContestTime(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestTime(r, s); }
static void trampContestProblems(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestProblems(r, s); }
static void trampContestSubmit(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestSubmit(r, s); }
static void trampContestSave(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestSave(r, s); }
static void trampContestEnd(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestEnd(r, s); }
static void trampContestKeep(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestKeep(r, s); }
static void trampContestDiscard(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestDiscard(r, s); }
static void trampContestHistory(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleContestHistory(r, s); }
static void trampPracticeSubmit(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handlePracticeSubmit(r, s); }
static void trampSolutions(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleSolutions(r, s); }
static void trampSolutionById(HttpRequest &r, HttpResponse &s, void *c) { ((ApiHandlers *)c)->handleSolutionById(r, s); }
