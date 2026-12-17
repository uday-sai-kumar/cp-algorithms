from collections import deque

def print_queue(label, queue):
    print(label + "=" + ",".join(map(str, queue)))

queue = deque([1, 2, 3], maxlen=3)
queue.append(4)
print_queue("bounded", queue)
queue.extendleft([7, 8])
print_queue("left_batch", queue)
queue.rotate(-1)
print_queue("rotated", queue)
print(f"pop_left={queue.popleft()}")
print_queue("remaining", queue)
