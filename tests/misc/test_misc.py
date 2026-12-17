from fractions import Fraction
from itertools import combinations, permutations
from math import gcd
from random import Random
import unittest

from misc_algorithms.cycles import floyd_cycle, josephus_survivor, josephus_survivor_recursive
from misc_algorithms.games import GameOutcome, game_outcomes, grundy_numbers, grundy_numbers_recursive
from misc_algorithms.puzzle15 import is_15_puzzle_solvable
from misc_algorithms.scheduling import (
    johnson_order, select_deadline_jobs, select_intervals, weighted_wait_order,
)
from misc_algorithms.sequences import (
    kth_smallest, maximum_subarray, maximum_subarray_recursive, mex, quickselect_recursive,
)
from misc_algorithms.stern_brocot import (
    farey_sequence, stern_brocot_decode, stern_brocot_decode_recursive,
    stern_brocot_path, stern_brocot_path_recursive,
)


class MiscTests(unittest.TestCase):
    def test_sequence_algorithms_against_exhaustive_ranges_and_sort(self):
        random = Random(91)
        self.assertEqual(mex([]), 0)
        with self.assertRaises(ValueError):
            maximum_subarray([])
        with self.assertRaises(IndexError):
            kth_smallest([1], -1)
        for _ in range(250):
            values = random.choices(range(-12, 13), k=random.randrange(1, 22))
            ordered = sorted(values)
            k = random.randrange(len(values))
            self.assertEqual(kth_smallest(values, k), ordered[k])
            self.assertEqual(quickselect_recursive(values, k), ordered[k])
            self.assertEqual(mex(values), next(i for i in range(len(values) + 1)
                                               if i not in values))
            answer = maximum_subarray(values)
            self.assertEqual(maximum_subarray_recursive(values), answer)
            self.assertEqual(sum(values[answer.left:answer.right]), answer.sum)
            self.assertEqual(answer.sum, max(
                sum(values[a:b]) for a in range(len(values))
                for b in range(a + 1, len(values) + 1)
            ))

    def test_cycle_statistics_and_josephus(self):
        random = Random(92)
        for count in range(1, 80):
            edges = random.choices(range(count), k=count)
            visited = {}
            start = vertex = random.randrange(count)
            while vertex not in visited:
                visited[vertex] = len(visited)
                vertex = edges[vertex]
            self.assertEqual(floyd_cycle(start, edges.__getitem__),
                             (visited[vertex], len(visited) - visited[vertex]))
            stride = random.randrange(1, 1 << 64)
            people, cursor = list(range(count)), 0
            while len(people) > 1:
                cursor = (cursor + stride - 1) % len(people)
                people.pop(cursor)
            self.assertEqual(josephus_survivor(count, stride), people[0])
            self.assertEqual(josephus_survivor_recursive(count, stride), people[0])

    def test_greedy_schedules_against_exhaustive_choice(self):
        random = Random(93)
        for _ in range(55):
            n = random.randrange(7)
            intervals = [(a := random.randrange(-5, 8), a + random.randrange(1, 7))
                         for _ in range(n)]
            machine_jobs = [(random.randrange(10), random.randrange(10))
                            for _ in range(n)]
            weighted = [(random.randrange(1, 12), random.randrange(12)) for _ in range(n)]
            deadline_jobs = [(random.randrange(8), random.randrange(1, 15)) for _ in range(n)]

            def compatible(ids):
                ordered = sorted(intervals[i] for i in ids)
                return all(a[1] <= b[0] for a, b in zip(ordered, ordered[1:]))

            def feasible(ids):
                elapsed = 0
                for i in sorted(ids, key=lambda j: deadline_jobs[j][1]):
                    duration, deadline = deadline_jobs[i]
                    elapsed += duration
                    if elapsed > deadline:
                        return False
                return True

            subsets = [ids for k in range(n + 1) for ids in combinations(range(n), k)]
            selected = select_intervals(intervals)
            self.assertTrue(compatible(selected))
            self.assertEqual(len(selected), max(map(len, filter(compatible, subsets))))
            selected = select_deadline_jobs(deadline_jobs)
            self.assertTrue(feasible(selected))
            self.assertEqual(len(selected), max(map(len, filter(feasible, subsets))))

            def makespan(order):
                first = second = 0
                for i in order:
                    a, b = machine_jobs[i]
                    first += a
                    second = max(first, second) + b
                return second

            def wait_penalty(order):
                total = elapsed = 0
                for i in order:
                    length, weight = weighted[i]
                    total += elapsed * weight
                    elapsed += length
                return total

            self.assertEqual(makespan(johnson_order(machine_jobs)),
                             min(map(makespan, permutations(range(n)))))
            self.assertEqual(wait_penalty(weighted_wait_order(weighted)),
                             min(map(wait_penalty, permutations(range(n)))))

    def test_games_against_fixpoint(self):
        random = Random(94)
        for _ in range(100):
            n = random.randrange(15)
            moves = [[v for v in range(n) if random.random() < 0.15] for _ in range(n)]
            results = [GameOutcome.DRAW] * n
            changed = True
            while changed:
                changed = False
                for u, options in enumerate(moves):
                    if results[u] != GameOutcome.DRAW:
                        continue
                    outcomes = {results[v] for v in options}
                    if GameOutcome.LOSE in outcomes:
                        results[u] = GameOutcome.WIN
                        changed = True
                    elif outcomes <= {GameOutcome.WIN}:
                        results[u] = GameOutcome.LOSE
                        changed = True
            self.assertEqual(game_outcomes(moves), results)

            dag = [[v for v in edges if v > u] for u, edges in enumerate(moves)]
            values = [0] * n
            for u in reversed(range(n)):
                children = {values[v] for v in dag[u]}
                values[u] = next(k for k in range(len(children) + 1) if k not in children)
            self.assertEqual(grundy_numbers(dag), values)
            self.assertEqual(grundy_numbers_recursive(dag), values)
        with self.assertRaises(ValueError):
            grundy_numbers([[0]])
        with self.assertRaises(ValueError):
            grundy_numbers_recursive([[0]])

    def test_fraction_paths_and_farey(self):
        for p in range(1, 36):
            for q in range(1, 36):
                divisor = gcd(p, q)
                path = stern_brocot_path(p, q)
                self.assertEqual(stern_brocot_path_recursive(p, q), path)
                self.assertEqual(stern_brocot_decode(path), (p // divisor, q // divisor))
                self.assertEqual(stern_brocot_decode_recursive(path), (p // divisor, q // divisor))
        for n in range(1, 24):
            expected = sorted({Fraction(a, b) for b in range(1, n + 1)
                               for a in range(b + 1)})
            self.assertEqual([Fraction(*pair) for pair in farey_sequence(n)], expected)

    def test_puzzle_known_legal_moves_and_tile_swap(self):
        random = Random(95)
        board, blank = list(range(1, 16)) + [0], 15
        for _ in range(180):
            row, col = divmod(blank, 4)
            neighbors = [(r, c) for r, c in ((row - 1, col), (row + 1, col),
                                              (row, col - 1), (row, col + 1))
                         if 0 <= r < 4 and 0 <= c < 4]
            r, c = random.choice(neighbors)
            other = 4 * r + c
            board[blank], board[other] = board[other], board[blank]
            blank = other
            self.assertTrue(is_15_puzzle_solvable(board))
            invalid = board.copy()
            a, b = invalid.index(1), invalid.index(2)
            invalid[a], invalid[b] = invalid[b], invalid[a]
            self.assertFalse(is_15_puzzle_solvable(invalid))
        with self.assertRaises(ValueError):
            is_15_puzzle_solvable([0] * 16)


if __name__ == "__main__":
    unittest.main()
