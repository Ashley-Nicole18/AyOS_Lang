
#include "scheduler.h"
#include <stddef.h>

/*
 * Records an execution interval in the Gantt chart.
 *
 * Consecutive intervals belonging to the same process
 * are merged into a single segment.
 *
 * Returns:
 *   0 - Success
 *   1 - Invalid interval or capacity exceeded
 */
int add_segment(
    ScheduleResult *result,
    int pid,
    int start_time,
    int end_time,
    bool idle
)
{
    /* Validate the result pointer and time interval */
    if (result == NULL ||
        start_time < 0 ||
        end_time <= start_time) {
        return 1;
    }

    int count = result->segment_count;

    /* Prevent access outside the segment array */
    if (count < 0 || count > MAX_SEGMENTS) {
        return 1;
    }

    /* Use a consistent PID value for idle intervals */
    if (idle) {
        pid = 0;
    }

    if (count == 0) {

        /* The Gantt chart must begin at time zero */
        if (start_time != 0) {
            return 1;
        }

    } else {

        /* Access the most recently recorded segment */
        GanttSegment *last = &result->segments[count - 1];

        /* Reject overlapping or noncontiguous intervals */
        if (start_time != last->end_time) {
            return 1;
        }

        /* Merge consecutive intervals of the same type */
        if (last->idle == idle && last->pid == pid) {
            last->end_time = end_time;
            return 0;
        }
    }

    /* Check capacity before inserting a new segment */
    if (count == MAX_SEGMENTS) {
        return 1;
    }

    /* Store the new Gantt chart segment */
    result->segments[count] = (GanttSegment) {
        .pid = pid,
        .start_time = start_time,
        .end_time = end_time,
        .idle = idle
    };

    result->segment_count++;

    return 0;
}
