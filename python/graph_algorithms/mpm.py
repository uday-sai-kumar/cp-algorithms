"""MPM blocking flow with explicit layered potential recomputation."""

from collections.abc import Sequence

from .preflow import CapacityEdge, _ResidualNetwork


def mpm_flow(n: int, edges: Sequence[CapacityEdge], source: int, sink: int) -> int:
    residual = _ResidualNetwork(n, edges, source, sink)
    total = 0
    while True:
        level, order = [-1] * n, [source]
        level[source] = 0
        for vertex in order:
            for edge in residual.outgoing[vertex]:
                neighbor = residual.to[edge]
                if residual.available[edge] and level[neighbor] == -1:
                    level[neighbor] = level[vertex] + 1
                    order.append(neighbor)
        if level[sink] == -1:
            return total
        alive = [0 <= depth < level[sink] or v == sink for v, depth in enumerate(level)]

        def route(reference: int, endpoint: int, amount: int, forward: bool) -> None:
            pending = [0] * n
            pending[reference] = amount
            step = 1 if forward else -1
            for vertex in order if forward else reversed(order):
                if vertex == endpoint or not pending[vertex]:
                    continue
                for index in residual.outgoing[vertex]:
                    neighbor = residual.to[index]
                    if not alive[neighbor] or level[neighbor] != level[vertex] + step:
                        continue
                    edge = index if forward else index ^ 1
                    sent = min(pending[vertex], residual.available[edge])
                    residual.push(edge, sent)
                    pending[vertex] -= sent
                    pending[neighbor] += sent
                    if not pending[vertex]:
                        break
                if pending[vertex]:
                    raise RuntimeError("incomplete MPM propagation")

        while alive[source] and alive[sink]:
            incoming, outgoing = [0] * n, [0] * n
            for vertex in order:
                if not alive[vertex]:
                    continue
                for edge in residual.outgoing[vertex]:
                    neighbor = residual.to[edge]
                    if alive[neighbor] and level[neighbor] == level[vertex] + 1:
                        outgoing[vertex] += residual.available[edge]
                        incoming[neighbor] += residual.available[edge]
            incoming[source] = outgoing[sink] = residual.capacity_bound
            reference = min((vertex for vertex in order if alive[vertex]),
                            key=lambda vertex: min(incoming[vertex], outgoing[vertex]))
            potential = min(incoming[reference], outgoing[reference])
            if potential:
                route(reference, source, potential, False)
                route(reference, sink, potential, True)
                total += potential
            alive[reference] = False
