#include "EvaluationEngine.h"
#include "../ds/IntArray.h"
#include "../ds/StringPtrArray.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <climits>
#endif

EvaluationEngine::EvaluationEngine(const char *tempDirPath)
    : tempDir(tempDirPath), compilerPath("g++"), compilerOk(false) {}

EvaluationEngine::~EvaluationEngine() {}

bool EvaluationEngine::readFileContents(const char *path, MyString &out) {
  FILE *fp = fopen(path, "rb");
  if (!fp) return false;
  char buf[1024];
  int bytesRead;
  while ((bytesRead = (int)fread(buf, 1, 1023, fp)) > 0) {
    buf[bytesRead] = '\0';
    out.append(buf);
  }
  fclose(fp);
  return true;
}

bool EvaluationEngine::init() {
#ifdef _WIN32
  CreateDirectoryA(tempDir.cstr(), NULL);

  // Check compiler availability using CreateProcess
  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  memset(&si, 0, sizeof(si));
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
  si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
  memset(&pi, 0, sizeof(pi));

  char cmd[] = "g++ --version";
  if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
    WaitForSingleObject(pi.hProcess, 5000);
    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    compilerOk = (exitCode == 0);
  } else {
    compilerOk = false;
  }
#else
  // Create temp directory (mkdir -p equivalent)
  mkdir(tempDir.cstr(), 0755);

  // Check compiler availability via popen
  FILE *fp = popen("g++ --version 2>/dev/null", "r");
  if (fp) {
    char buf[256];
    if (fgets(buf, sizeof(buf), fp) != NULL) {
      compilerOk = true;
    }
    int status = pclose(fp);
    if (status != 0) compilerOk = false;
  } else {
    compilerOk = false;
  }
#endif
  return compilerOk;
}

// extract paramter names from function signature
void EvaluationEngine::extractParamNames(Problem *problem,
                                         StringPtrArray &names) {
  const char *funcSig = problem->getFunctionSignature();
  MyString sig(funcSig);
  int parenS = sig.indexOf('(', 0);
  int parenE = sig.length() - 1;
  if (parenS < 0) return;
  MyString inner;
  sig.substring(parenS + 1, parenE, inner);
  if (inner.length() == 0) return;
  StringPtrArray parts;
  inner.split(',', parts);
  for (int i = 0; i < parts.size(); i++) {
    parts.get(i)->trim();
    const char *p = parts.get(i)->cstr();
    int plen = parts.get(i)->length();
    bool hasArr = plen >= 2 && p[plen - 1] == ']' && p[plen - 2] == '[';
    int searchEnd = hasArr ? plen - 2 : plen; // skip [] at end
    int lastSpace = -1;
    for (int j = searchEnd - 1; j >= 0; j--) {
      if (p[j] == ' ') { lastSpace = j; break; }
    }
    if (lastSpace > 0) {
      MyString *nm = new MyString();
      parts.get(i)->substring(lastSpace + 1, searchEnd, *nm);
      nm->trim();
      names.push(nm);
    } else {
      names.push(new MyString(p));
    }
    delete parts.get(i);
  }
}

// Wraps user's function body in a complete C++ program with I/O handling.
// Generates a main() that reads test input, calls solve(), and prints output.
// Selects I/O pattern based on parameter types (int, int[], char*, bool, etc.).
void EvaluationEngine::buildTestHarness(Problem *problem, const char *userCode,
                                        MyString &out) {
  out.append("#include<iostream>\n#include<cstring>\n#include<string>\n#include<sstream>\nusing namespace std;\n\n");
  out.append(userCode);
  out.append("\n\nint main(){\n");

  const char *retType = problem->getReturnType();
  int paramCount = problem->getParamCount();

  StringPtrArray paramNames;
  extractParamNames(problem, paramNames);

  IntArray intParamIndices;
  IntArray outParamIndices;
  int charOutParam = -1;

  for (int p = 0; p < paramCount; p++) {
    MyString pts(problem->getParamType(p));
    bool isArray = pts.equals("int[]") || pts.equals("int*") || pts.equals("int []");
    if (isArray && p < paramNames.size() && paramNames.get(p)->contains("out"))
      outParamIndices.push(p);
    if (pts.equals("char*") && p < paramNames.size() && paramNames.get(p)->contains("out"))
      charOutParam = p;
    if (pts.equals("int") || pts.equals("long long"))
      intParamIndices.push(p);
  }

  for (int p = 0; p < paramCount; p++) {
    const char *pt = problem->getParamType(p);
    MyString pts(pt);
    bool isArray = pts.equals("int[]") || pts.equals("int*") || pts.equals("int []");
    bool isCharPtr = pts.equals("char*");
    bool isCharArr = pts.equals("char[]");

    bool isOut = false;
    for (int k = 0; k < outParamIndices.size(); k++)
      if (outParamIndices.get(k) == p) { isOut = true; break; }
    if (charOutParam == p) isOut = true;

    if (isOut && isArray) {
      out.append("  int *_p");
      out.appendInt(p);
      out.append(" = new int[100001];\n");
    } else if (isOut && isCharPtr) {
      out.append("  char *_p");
      out.appendInt(p);
      out.append(" = new char[100001];\n");
      out.append("  _p");
      out.appendInt(p);
      out.append("[0] = '\\0';\n");
    } else if (isArray) {
      out.append("  int _sz");
      out.appendInt(p);
      out.append(" = 0;\n");
      out.append("  int *_p");
      out.appendInt(p);
      out.append(" = new int[100001];\n");
      out.append("  { string _line; getline(cin, _line); istringstream _iss(_line);\n");
      out.append("    int _v; while(_iss >> _v){ _p");
      out.appendInt(p);
      out.append("[_sz");
      out.appendInt(p);
      out.append("++] = _v; } }\n");
    } else if (pts.equals("int") || pts.equals("long long")) {
      out.append("  ");
      out.append(pt);
      out.append(" _p");
      out.appendInt(p);
      out.append(";\n");
      out.append("  cin >> _p");
      out.appendInt(p);
      out.append("; cin.ignore();\n");
    } else if (isCharPtr || isCharArr) {
      out.append("  string _s");
      out.appendInt(p);
      out.append(";\n");
      out.append("  getline(cin, _s");
      out.appendInt(p);
      out.append(");\n");
      out.append("  char *_p");
      out.appendInt(p);
      out.append(" = new char[_s");
      out.appendInt(p);
      out.append(".size()+1];\n");
      out.append("  strcpy(_p");
      out.appendInt(p);
      out.append(", _s");
      out.appendInt(p);
      out.append(".c_str());\n");
    } else if (pts.equals("bool")) {
      out.append("  bool _p");
      out.appendInt(p);
      out.append(";\n");
      out.append("  { int _tmp; cin >> _tmp; cin.ignore(); _p");
      out.appendInt(p);
      out.append(" = _tmp != 0; }\n");
    } else {
      out.append("  ");
      out.append(pt);
      out.append(" _p");
      out.appendInt(p);
      out.append(";\n");
      out.append("  cin >> _p");
      out.appendInt(p);
      out.append("; cin.ignore();\n");
    }
  }

  out.append("  ");
  if (!MyString(retType).equals("void")) {
    out.append(retType);
    out.append(" _result = ");
  }
  out.append("solve(");
  for (int p = 0; p < paramCount; p++) {
    if (p > 0) out.append(", ");
    out.append("_p");
    out.appendInt(p);
  }
  out.append(");\n");

  if (outParamIndices.size() > 0) {
    int outP = outParamIndices.get(0);
    out.append("  for(int _i=0;_i<_result;_i++){\n");
    out.append("    if(_i>0) cout << \" \";\n");
    out.append("    cout << _p");
    out.appendInt(outP);
    out.append("[_i];\n");
    out.append("  }\n  cout << endl;\n");
  } else if (charOutParam >= 0) {
    out.append("  cout << _p");
    out.appendInt(charOutParam);
    out.append(" << endl;\n");
  } else if (MyString(retType).equals("int") || MyString(retType).equals("long long")) {
    out.append("  cout << _result << endl;\n");
  } else if (MyString(retType).equals("bool")) {
    out.append("  cout << (_result ? \"true\" : \"false\") << endl;\n");
  } else if (MyString(retType).equals("char*")) {
    out.append("  cout << _result << endl;\n");
  }

  out.append("  return 0;\n}\n");

  for (int i = 0; i < paramNames.size(); i++)
    delete paramNames.get(i);
}

// ---------------------------------------------------------------------------
// Platform-specific helpers for running child processes with I/O redirection
// and timeouts.
// ---------------------------------------------------------------------------

#ifdef _WIN32

// Run a command with optional stdin/stdout file redirection, returns exit code.
// timeoutMs=0 means no timeout. Sets timedOut flag if timeout fires.
static int runProcess(const char *cmdLine, const char *stdinFile,
                      const char *stdoutFile, const char *stderrFile,
                      int timeoutMs, bool &timedOut) {
  timedOut = false;
  SECURITY_ATTRIBUTES sa;
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;
  sa.lpSecurityDescriptor = NULL;

  HANDLE hIn = INVALID_HANDLE_VALUE;
  HANDLE hOut = INVALID_HANDLE_VALUE;
  HANDLE hErr = INVALID_HANDLE_VALUE;

  if (stdinFile) {
    hIn = CreateFileA(stdinFile, GENERIC_READ, FILE_SHARE_READ,
                      &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  }
  if (stdoutFile) {
    hOut = CreateFileA(stdoutFile, GENERIC_WRITE, 0,
                       &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  }
  if (stderrFile) {
    hErr = CreateFileA(stderrFile, GENERIC_WRITE, 0,
                       &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
  }

  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  memset(&si, 0, sizeof(si));
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdInput  = (hIn  != INVALID_HANDLE_VALUE) ? hIn  : GetStdHandle(STD_INPUT_HANDLE);
  si.hStdOutput = (hOut != INVALID_HANDLE_VALUE) ? hOut : GetStdHandle(STD_OUTPUT_HANDLE);
  si.hStdError  = (hErr != INVALID_HANDLE_VALUE) ? hErr : GetStdHandle(STD_ERROR_HANDLE);
  memset(&pi, 0, sizeof(pi));

  // CreateProcessA needs a mutable copy of the command line
  char cmdBuf[2048];
  int ci = 0;
  while (*cmdLine && ci < 2046) cmdBuf[ci++] = *cmdLine++;
  cmdBuf[ci] = '\0';

  int exitCode = 1;
  if (CreateProcessA(NULL, cmdBuf, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
    DWORD waitRes = WaitForSingleObject(pi.hProcess, timeoutMs > 0 ? (DWORD)timeoutMs : INFINITE);
    if (waitRes == WAIT_TIMEOUT) {
      TerminateProcess(pi.hProcess, 1);
      timedOut = true;
      exitCode = 1;
    } else {
      DWORD ec = 1;
      GetExitCodeProcess(pi.hProcess, &ec);
      exitCode = (int)ec;
    }
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
  }

  if (hIn  != INVALID_HANDLE_VALUE) CloseHandle(hIn);
  if (hOut != INVALID_HANDLE_VALUE) CloseHandle(hOut);
  if (hErr != INVALID_HANDLE_VALUE) CloseHandle(hErr);

  return exitCode;
}

static void getFullPath(const char *rel, char *out, int outSize) {
  GetFullPathNameA(rel, outSize, out, NULL);
}

#else // POSIX (Linux / macOS)

static int runProcess(const char *cmdLine, const char *stdinFile,
                      const char *stdoutFile, const char *stderrFile,
                      int timeoutMs, bool &timedOut) {
  timedOut = false;

  pid_t pid = fork();
  if (pid < 0) return 1; // fork failed

  if (pid == 0) {
    // Child process — set up redirections
    if (stdinFile) {
      int fd = open(stdinFile, O_RDONLY);
      if (fd >= 0) { dup2(fd, STDIN_FILENO); close(fd); }
    }
    if (stdoutFile) {
      int fd = open(stdoutFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
      if (fd >= 0) { dup2(fd, STDOUT_FILENO); close(fd); }
    }
    if (stderrFile) {
      int fd = open(stderrFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
      if (fd >= 0) { dup2(fd, STDERR_FILENO); close(fd); }
    }
    // Execute via shell to handle quoted paths, etc.
    execl("/bin/sh", "sh", "-c", cmdLine, (char *)NULL);
    _exit(127); // exec failed
  }

  // Parent process — wait with timeout
  if (timeoutMs <= 0) {
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
  }

  // Poll-based timeout (in 10ms increments)
  int elapsed = 0;
  int status = 0;
  while (elapsed < timeoutMs) {
    pid_t ret = waitpid(pid, &status, WNOHANG);
    if (ret > 0) {
      return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    }
    if (ret < 0) return 1;
    usleep(10000); // 10ms
    elapsed += 10;
  }
  // Timed out — kill the child
  kill(pid, SIGKILL);
  waitpid(pid, &status, 0);
  timedOut = true;
  return 1;
}

static void getFullPath(const char *rel, char *out, int outSize) {
  char *resolved = realpath(rel, NULL);
  if (resolved) {
    strncpy(out, resolved, outSize - 1);
    out[outSize - 1] = '\0';
    free(resolved);
  } else {
    // realpath fails if file doesn't exist yet; use the relative path as-is
    strncpy(out, rel, outSize - 1);
    out[outSize - 1] = '\0';
  }
}

#endif // _WIN32

void EvaluationEngine::evaluate(Problem *problem, const char *userCode,
                                Submission &outSubmission) {
  // check compiler exists
  if (!compilerOk) {
    outSubmission.setVerdict("CE");
    outSubmission.setCompilerOutput("Compiler not available");
    return;
  }

  MyString srcPath(tempDir);
  srcPath.append("/solution.cpp");

  MyString exePath(tempDir);
#ifdef _WIN32
  exePath.append("/solution.exe");
#else
  exePath.append("/solution");
#endif

  MyString errPath(tempDir);
  errPath.append("/compile_err.txt");

  MyString harness;
  buildTestHarness(problem, userCode, harness);

  FILE *fp = fopen(srcPath.cstr(), "wb");
  if (!fp) {
    outSubmission.setVerdict("CE");
    outSubmission.setCompilerOutput("Cannot write source file");
    return;
  }
  fwrite(harness.cstr(), 1, harness.length(), fp);
  fclose(fp);

  // Compile with 10 second timeout
  char fullSrc[1024], fullExe[1024], fullErr[1024];
  getFullPath(srcPath.cstr(), fullSrc, sizeof(fullSrc));
  getFullPath(exePath.cstr(), fullExe, sizeof(fullExe));
  getFullPath(errPath.cstr(), fullErr, sizeof(fullErr));

  MyString compileCmd(compilerPath);
  compileCmd.append(" -std=c++17 -o \"");
  compileCmd.append(fullExe);
  compileCmd.append("\" \"");
  compileCmd.append(fullSrc);
  compileCmd.append("\"");

  bool compileTimedOut = false;
  int compileResult = runProcess(compileCmd.cstr(), NULL, NULL, fullErr,
                                 10000, compileTimedOut);

  if (compileResult != 0) {
    outSubmission.setVerdict("CE");
    MyString errContent;
    readFileContents(errPath.cstr(), errContent);
    if (errContent.length() > 8192) {
      MyString trimmed;
      errContent.substring(0, 8192, trimmed);
      errContent = trimmed;
    }
    outSubmission.setCompilerOutput(errContent.cstr());
    remove(srcPath.cstr());
    remove(errPath.cstr());
    return;
  }
  remove(errPath.cstr());

#ifndef _WIN32
  // Make the compiled binary executable on POSIX
  chmod(fullExe, 0755);
#endif

  // Run each test case with 5 second timeout
  for (int t = 0; t < problem->getTestCaseCount(); t++) {
    TestCase *tc = problem->getTestCase(t);

    MyString inPath(tempDir);
    inPath.append("/input.txt");
    MyString outPath(tempDir);
    outPath.append("/output.txt");

    fp = fopen(inPath.cstr(), "wb");
    if (fp) {
      fwrite(tc->getInput(), 1, MyString(tc->getInput()).length(), fp);
      fclose(fp);
    }

    char fullIn[1024], fullOut[1024];
    getFullPath(inPath.cstr(), fullIn, sizeof(fullIn));
    getFullPath(outPath.cstr(), fullOut, sizeof(fullOut));

    // Build run command: quote the exe path
    MyString runCmd("\"");
    runCmd.append(fullExe);
    runCmd.append("\"");

    bool timedOut = false;
    int runResult = runProcess(runCmd.cstr(), fullIn, fullOut, NULL,
                               5000, timedOut);

    if (timedOut) {
      outSubmission.setVerdict("TLE");
      remove(srcPath.cstr());
      remove(exePath.cstr());
      remove(inPath.cstr());
      remove(outPath.cstr());
      return;
    }

    if (runResult != 0) {
      outSubmission.setVerdict("RE");
      outSubmission.setFailureDetails(tc->getInput(), tc->getExpectedOutput(), "(runtime error)");
      remove(srcPath.cstr());
      remove(exePath.cstr());
      remove(inPath.cstr());
      remove(outPath.cstr());
      return;
    }

    // compare output with expected
    MyString runOut;
    readFileContents(outPath.cstr(), runOut);
    runOut.trim();

    MyString expected(tc->getExpectedOutput());
    expected.trim();

    remove(inPath.cstr());
    remove(outPath.cstr());

    if (!runOut.equals(expected)) {
      outSubmission.setVerdict("WA");
      outSubmission.setFailureDetails(tc->getInput(), tc->getExpectedOutput(), runOut.cstr());
      remove(srcPath.cstr());
      remove(exePath.cstr());
      return;
    }
  }

  outSubmission.setVerdict("AC"); // all tests passed
  remove(srcPath.cstr());
  remove(exePath.cstr());
}
