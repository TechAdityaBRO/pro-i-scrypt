#include <assert.h>
#include <stdint.h>
extern int64_t proisc_x86_64_add_i64(int64_t left, int64_t right);
int main(void) {
    assert(proisc_x86_64_add_i64(19, 23) == 42);
    assert(proisc_x86_64_add_i64(-5, 8) == 3);
    return 0;
}
