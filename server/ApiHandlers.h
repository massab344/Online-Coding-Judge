#ifndef APIHANDLERS_H
#define APIHANDLERS_H

#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Router.h"
#include "../logic/UserManager.h"
#include "../logic/ContestManager.h"
#include "../logic/ProblemBank.h"
#include "../logic/EvaluationEngine.h"
#include "../logic/PersistenceManager.h"
#include "../vfs/Volume.h"

class ApiHandlers {
private:
    UserManager *um;
    ContestManager *cm;
    ProblemBank *bank;
    EvaluationEngine *eval;
    PersistenceManager *pm;
    Volume *volume;

public:
    ApiHandlers(UserManager *um, ContestManager *cm, ProblemBank *bank,
                EvaluationEngine *eval, PersistenceManager *pm, Volume *vol);

    void registerAll(Router *r);

    bool authenticate(HttpRequest &req, HttpResponse &res, MyString &outUsername);
    bool authenticateVerified(HttpRequest &req, HttpResponse &res, MyString &outUsername);

    void handleRegister(HttpRequest &req, HttpResponse &res);
    void handleVerify(HttpRequest &req, HttpResponse &res);
    void handleLogin(HttpRequest &req, HttpResponse &res);
    void handleLogout(HttpRequest &req, HttpResponse &res);
    void handleDeleteRequest(HttpRequest &req, HttpResponse &res);
    void handleAccountConfirm(HttpRequest &req, HttpResponse &res);
    void handleProfile(HttpRequest &req, HttpResponse &res);
    void handleProblems(HttpRequest &req, HttpResponse &res);
    void handleProblemById(HttpRequest &req, HttpResponse &res);
    void handleContestStart(HttpRequest &req, HttpResponse &res);
    void handleContestStatus(HttpRequest &req, HttpResponse &res);
    void handleContestTime(HttpRequest &req, HttpResponse &res);
    void handleContestProblems(HttpRequest &req, HttpResponse &res);
    void handleContestSubmit(HttpRequest &req, HttpResponse &res);
    void handleContestSave(HttpRequest &req, HttpResponse &res);
    void handleContestEnd(HttpRequest &req, HttpResponse &res);
    void handleContestKeep(HttpRequest &req, HttpResponse &res);
    void handleContestDiscard(HttpRequest &req, HttpResponse &res);
    void handleContestHistory(HttpRequest &req, HttpResponse &res);
    void handlePracticeSubmit(HttpRequest &req, HttpResponse &res);
    void handleSolutions(HttpRequest &req, HttpResponse &res);
    void handleSolutionById(HttpRequest &req, HttpResponse &res);
};

#endif
