"""Counts of connected simple labeled graphs by size."""


def connected_graph_counts(limit: int, modulus: int) -> list[int]:
    if limit < 0 or modulus <= 0:
        raise ValueError("need a nonnegative limit and positive modulus")
    all_graphs = [0] * (limit + 1)
    connected = [0] * (limit + 1)
    choose = [0] * (limit + 1)
    all_graphs[0] = choose[0] = edge_options = 1 % modulus
    for n in range(1, limit + 1):
        all_graphs[n] = all_graphs[n - 1] * edge_options % modulus
        edge_options = 2 * edge_options % modulus
        disconnected = sum(choose[k - 1] * connected[k] * all_graphs[n - k]
                           for k in range(1, n))
        connected[n] = (all_graphs[n] - disconnected) % modulus
        for k in range(n, 0, -1):
            choose[k] = (choose[k] + choose[k - 1]) % modulus
    return connected
