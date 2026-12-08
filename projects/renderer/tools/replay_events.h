/*
 * replay_events.h: which graphics tasks of a capture bt_replay draws. C99.
 *
 * DEC-130: a capture often ends with a graphics task recorded AFTER the last
 * VI event. That task draws the next frame, often into the buffer the last VI
 * shows. GLideN64 presents at the VI (VI_UpdateScreen), so the frame it shows
 * holds the content from before that task; drawing it as well shows a frame
 * the VI never showed (the intro's tree and text one step ahead, ward
 * cap_40957 / cap_44068). bt_replay therefore draws only the tasks up to the
 * last VI event.
 *
 * events.bin is a little-endian uint32 stream: type 1 is 16 OSTask words and a
 * snapshot index (only OSTask type 1, graphics, counts as a task); type 2 is
 * the VI count and 14 ViRegs words.
 */
#ifndef BT_REPLAY_EVENTS_H
#define BT_REPLAY_EVENTS_H

#include <stddef.h>
#include <stdint.h>

static uint32_t replay_ev_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

/* The number of leading graphics tasks to draw: the tasks recorded before the
 * last VI event. Returns *nTasks (all of them) when no VI event follows any
 * task; *nTasks gets the total graphics-task count. Stops at a truncated or
 * unknown event, as bt_replay's own walk does. */
static int replay_tasks_to_vi(const uint8_t *ev, size_t size, int *nTasks)
{
    size_t pos = 0;
    int n = 0, lastVi = 0, sawVi = 0;

    while (pos + 4 <= size) {
        uint32_t type = replay_ev_le32(ev + pos);

        pos += 4;
        if (type == 1) {
            if (pos + 68 > size) {
                break;
            }
            if (replay_ev_le32(ev + pos) == 1) {
                n++;
            }
            pos += 68;
        } else if (type == 2) {
            if (pos + 4 + 14 * 4 > size) {
                break;
            }
            if (n > 0) {
                lastVi = n;
                sawVi = 1;
            }
            pos += 4 + 14 * 4;
        } else {
            break;
        }
    }
    if (nTasks) {
        *nTasks = n;
    }
    return sawVi ? lastVi : n;
}

#endif /* BT_REPLAY_EVENTS_H */
