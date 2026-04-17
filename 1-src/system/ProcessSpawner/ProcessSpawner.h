// ============================================================================
// MODULE: ProcessSpawner.h
// TOPIC: Process Creation
// DOMAIN IMPACT:
//   - Automotive: launching diagnostic tools
//   - Robotics: spawning mapping/localization processes
//   - Medical: launching reconstruction pipelines
//   - Networking: helper daemons
// DESCRIPTION:
//   - Demonstrates fork + exec with error handling.
// V&V FOCUS:
//   - Parent/child separation
//   - Error-path coverage
//   - No zombie processes
// PITFALLS:
//   - Forgetting waitpid
//   - Using unsafe functions after fork
// ============================================================================

#pragma once
#include <unistd.h>
#include <sys/wait.h>
#include <stdexcept>

class ProcessSpawner {
public:
    static int run(const char* program) {
        pid_t pid = fork();
        if (pid < 0) throw std::runtime_error("fork failed");

        if (pid == 0) {
            execlp(program, program, nullptr);
            _exit(127); // exec failed
        }

        int status = 0;
        waitpid(pid, &status, 0);
        return status;
    }
};
