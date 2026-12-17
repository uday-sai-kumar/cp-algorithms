from collections import deque
from heapq import heapify, heappop

lifo = [4, 9]
fifo = deque([4, 9])
jobs = [(2, 0, "station"), (1, 1, "mall"), (1, 2, "shop")]
heapify(jobs)
print(f"last_in={lifo.pop()}")
print(f"first_in={fifo.popleft()}")
print("priority_order=" + ",".join(heappop(jobs)[2] for _ in range(len(jobs))))
