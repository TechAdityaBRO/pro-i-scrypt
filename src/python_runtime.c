#include "python_runtime.h"
#include <Python.h>
#include <stdio.h>

int proisc_python_run_file(const char *path) {
    if (path == NULL || path[0] == '\0') {
        fprintf(stderr, "proisc: missing Python script path\n");
        return 2;
    }
    Py_Initialize();
    if (!Py_IsInitialized()) {
        fprintf(stderr, "proisc: failed to initialize CPython\n");
        return 1;
    }
    FILE *script = fopen(path, "rb");
    if (script == NULL) {
        perror(path);
        (void)Py_FinalizeEx();
        return 1;
    }
    int result = PyRun_SimpleFileExFlags(script, path, 1, NULL);
    if (result != 0 && PyErr_Occurred()) PyErr_Print();
    if (Py_FinalizeEx() < 0) return 120;
    return result == 0 ? 0 : 1;
}
