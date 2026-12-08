/*
 * test_replay_events: DEC-130, bt_replay draws only the graphics tasks
 * recorded before the last VI event (tools/replay_events.h). C99.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "replay_events.h"

static int failures;

static void check(int ok, const char *name)
{
    printf("  %-60s %s\n", name, ok ? "ok" : "FAIL");
    if (!ok) failures++;
}

static uint8_t buf[4096];
static size_t len;

static void put32(uint32_t v)
{
    buf[len++] = (uint8_t)v;
    buf[len++] = (uint8_t)(v >> 8);
    buf[len++] = (uint8_t)(v >> 16);
    buf[len++] = (uint8_t)(v >> 24);
}

static void task(uint32_t osType)
{
    int i;

    put32(1);
    put32(osType);              /* OSTask word 0: 1 = graphics */
    for (i = 1; i < 16; i++) put32(0);
    put32(0);                   /* snapshot index */
}

static void vi(uint32_t count)
{
    int i;

    put32(2);
    put32(count);
    for (i = 0; i < 14; i++) put32(0);
}

int main(void)
{
    int all = -1, n;

    /* The intro captures' shape: V V T V V V T ... V V V T. The last task has
     * no VI after it, so it is not drawn. */
    len = 0;
    vi(1); vi(2); task(1); vi(3); vi(4); vi(5); task(1); vi(6); task(1);
    n = replay_tasks_to_vi(buf, len, &all);
    check(all == 3 && n == 2, "a trailing task after the last VI is dropped");

    /* Ends with a VI: every task is drawn. */
    len = 0;
    vi(1); task(1); vi(2); task(1); vi(3);
    n = replay_tasks_to_vi(buf, len, &all);
    check(all == 2 && n == 2, "a capture ending with a VI keeps every task");

    /* Audio tasks (OSTask type 2) are not graphics tasks. */
    len = 0;
    task(1); vi(1); task(2); task(1);
    n = replay_tasks_to_vi(buf, len, &all);
    check(all == 2 && n == 1, "only graphics tasks count");

    /* No VI after any task (VI only before): draw everything. */
    len = 0;
    vi(1); task(1); task(1);
    n = replay_tasks_to_vi(buf, len, &all);
    check(all == 2 && n == 2, "no VI after a task: every task is drawn");

    /* A truncated VI event is not a boundary. */
    len = 0;
    task(1); vi(1); task(1);
    put32(2); put32(7);
    n = replay_tasks_to_vi(buf, len, &all);
    check(all == 2 && n == 1, "a truncated VI event is ignored");

    if (failures) {
        fprintf(stderr, "test_replay_events: %d failure(s)\n", failures);
        return 1;
    }
    puts("test_replay_events: all checks passed");
    return 0;
}
