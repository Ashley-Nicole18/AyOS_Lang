
#include "scheduler.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    ScheduleResult result = {0};

    /* Test 1: CPU idle interval */
    assert(add_segment(&result, 0, 0, 2, true) == 0);

    /* Test 2: Normal execution and merging */
    assert(add_segment(&result, 1, 2, 3, false) == 0);
    assert(add_segment(&result, 1, 3, 5, false) == 0);

    assert(result.segment_count == 2);
    assert(result.segments[1].end_time == 5);

    /* Test 3: Separate execution intervals */
    assert(add_segment(&result, 2, 5, 7, false) == 0);
    assert(add_segment(&result, 1, 7, 10, false) == 0);

    assert(result.segment_count == 4);

    /* Test 4: Reject overlapping intervals */
    assert(add_segment(&result, 3, 9, 12, false) != 0);

    /* Test 5: Reject gaps */
    assert(add_segment(&result, 3, 11, 12, false) != 0);

    /* Test 6: Reject zero-duration intervals */
    assert(add_segment(&result, 3, 10, 10, false) != 0);

    /* Test 7: Reject NULL pointers */
    assert(add_segment(NULL, 3, 10, 11, false) != 0);

    assert(result.segment_count == 4);

    /* Test 8: Segment capacity */
    ScheduleResult full = {0};

    for (int i = 0; i < MAX_SEGMENTS; i++) {
        assert(add_segment(
            &full, i % 2 + 1, i, i + 1, false
        ) == 0);
    }

    assert(add_segment(
        &full, 2, MAX_SEGMENTS, MAX_SEGMENTS + 1, false
    ) != 0);

    assert(full.segment_count == MAX_SEGMENTS);

    /* Test 9: Merging at full capacity */
    assert(add_segment(
        &full, 1, MAX_SEGMENTS, MAX_SEGMENTS + 1, false
    ) == 0);

    puts("All scheduler utility tests passed.");

    return 0;
}
