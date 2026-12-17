from itertools import islice

def even_squares(stop):
    for value in range(1, stop):
        if value % 2 == 0:
            yield value * value

squares = islice(even_squares(10), 3)
print(f"first={next(squares)}")
stored = list(squares)
print("rest=" + ",".join(map(str, stored)))
