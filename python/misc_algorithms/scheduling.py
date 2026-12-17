"""Greedy interval, two-machine, weighted-wait, and deadline schedules."""

from collections.abc import Sequence
from fractions import Fraction
from heapq import heappop, heappush


def select_intervals(intervals: Sequence[tuple[int, int]]) -> list[int]:
    if any(start >= end for start, end in intervals):
        raise ValueError("expected nonempty intervals")
    order = sorted(range(len(intervals)),
                   key=lambda i: (intervals[i][1], intervals[i][0], i))
    finish = None
    selected = []
    for i in order:
        begin, end = intervals[i]
        if finish is None or begin >= finish:
            selected.append(i)
            finish = end
    return selected


def johnson_order(jobs: Sequence[tuple[int, int]]) -> list[int]:
    """Minimize the makespan of jobs that visit machines 1 and 2 in order."""
    first, second = [], []
    for i, (a, b) in enumerate(jobs):
        if min(a, b) < 0:
            raise ValueError("durations must be nonnegative")
        (first if a <= b else second).append(i)
    first.sort(key=lambda i: jobs[i][0])
    second.sort(key=lambda i: jobs[i][1], reverse=True)
    return first + second


def weighted_wait_order(jobs: Sequence[tuple[int, int]]) -> list[int]:
    """Minimize total weight times starting time for one-machine jobs."""
    if any(duration <= 0 or weight < 0 for duration, weight in jobs):
        raise ValueError("duration must be positive and weight nonnegative")
    return sorted(range(len(jobs)),
                  key=lambda i: Fraction(jobs[i][1], jobs[i][0]), reverse=True)


def select_deadline_jobs(jobs: Sequence[tuple[int, int]]) -> list[int]:
    """Return an earliest-deadline schedule with the maximum number of jobs."""
    if any(min(duration, deadline) < 0 for duration, deadline in jobs):
        raise ValueError("durations and deadlines must be nonnegative")
    order = sorted(range(len(jobs)), key=lambda i: (jobs[i][1], i))
    chosen = []
    elapsed = 0
    for i in order:
        duration, deadline = jobs[i]
        elapsed += duration
        heappush(chosen, (-duration, i))
        if elapsed > deadline:
            removed, _ = heappop(chosen)
            elapsed += removed
    return sorted((i for _, i in chosen), key=lambda i: (jobs[i][1], i))
