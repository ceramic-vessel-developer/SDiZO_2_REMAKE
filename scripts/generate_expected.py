#!/usr/bin/env python3
"""Generate expected result files from input_files graphs."""

from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INPUT_DIR = ROOT / "input_files"
OUTPUT_DIR = ROOT / "expected_results"

DIJKSTRA_NEGATIVE_MSG = (
    "Algorytm Dijkstry nie obsluguje ujemnych wag. Uzyj Bellmana-Forda."
)


def load_graph(path: Path) -> tuple[int, list[tuple[int, int, int]]]:
    lines = path.read_text(encoding="utf-8").strip().splitlines()
    v, e = map(int, lines[0].split())
    edges = [tuple(map(int, line.split())) for line in lines[1:] if line.strip()]
    return v, edges


class DSU:
    def __init__(self, n: int) -> None:
        self.parent = list(range(n))
        self.rank = [0] * n

    def find(self, x: int) -> int:
        while self.parent[x] != x:
            self.parent[x] = self.parent[self.parent[x]]
            x = self.parent[x]
        return x

    def union(self, a: int, b: int) -> bool:
        ra, rb = self.find(a), self.find(b)
        if ra == rb:
            return False
        if self.rank[ra] < self.rank[rb]:
            ra, rb = rb, ra
        self.parent[rb] = ra
        if self.rank[ra] == self.rank[rb]:
            self.rank[ra] += 1
        return True


def kruskal_mst(v: int, edges: list[tuple[int, int, int]]) -> list[tuple[int, int, int]]:
    dsu = DSU(v)
    mst: list[tuple[int, int, int]] = []
    for u, w, weight in sorted(edges, key=lambda item: item[2]):
        if dsu.union(u, w):
            mst.append((min(u, w), max(u, w), weight))
    return sorted(mst)


def prim_mst(v: int, edges: list[tuple[int, int, int]]) -> list[tuple[int, int, int]]:
    adj: list[list[tuple[int, int]]] = [[] for _ in range(v)]
    for u, w, weight in edges:
        adj[u].append((w, weight))
        adj[w].append((u, weight))

    in_tree = [False] * v
    parent = [-1] * v
    key = [10**18] * v
    key[0] = 0

    for _ in range(v):
        u = min((i for i in range(v) if not in_tree[i]), key=lambda i: key[i])
        in_tree[u] = True
        for neighbour, weight in adj[u]:
            if not in_tree[neighbour] and weight < key[neighbour]:
                key[neighbour] = weight
                parent[neighbour] = u

    mst = []
    for i in range(1, v):
        u = parent[i]
        weight = next(w for n, w in adj[u] if n == i)
        mst.append((min(u, i), max(u, i), weight))
    return sorted(mst)


def has_negative_weights(edges: list[tuple[int, int, int]]) -> bool:
    return any(weight < 0 for _, _, weight in edges)


def bellman_ford(v: int, edges: list[tuple[int, int, int]], directed: bool, source: int, target: int):
    dist = [10**18] * v
    parent = [-1] * v
    dist[source] = 0

    edge_list = edges if directed else [
        (u, w, weight) for u, w, weight in edges for u, w, weight in [(u, w, weight), (w, u, weight)]
    ]

    for _ in range(v - 1):
        updated = False
        for u, w, weight in edge_list:
            if dist[u] != 10**18 and dist[u] + weight < dist[w]:
                dist[w] = dist[u] + weight
                parent[w] = u
                updated = True
        if not updated:
            break

    negative_cycle = False
    for u, w, weight in edge_list:
        if dist[u] != 10**18 and dist[u] + weight < dist[w]:
            negative_cycle = True
            break

    if negative_cycle:
        for _ in range(v):
            changed = False
            for u, w, weight in edge_list:
                if dist[u] != 10**18 and dist[u] + weight < dist[w]:
                    dist[w] = dist[u] + weight
                    parent[w] = u
                    changed = True
            if not changed:
                break
        for u, w, weight in edge_list:
            if dist[u] != 10**18 and dist[u] + weight < dist[w]:
                dist[w] = -(10**18)
                dist[u] = -(10**18)

        for _ in range(v):
            changed = False
            for u, w, weight in edge_list:
                if dist[u] == -(10**18):
                    if dist[w] != -(10**18):
                        dist[w] = -(10**18)
                        changed = True
                if not directed and dist[w] == -(10**18):
                    if dist[u] != -(10**18):
                        dist[u] = -(10**18)
                        changed = True
            if not changed:
                break

    if dist[target] == 10**18 or dist[target] == -(10**18):
        return None, None
    path = []
    current = target
    seen = set()
    while current != -1 and current not in seen:
        seen.add(current)
        path.append(current)
        current = parent[current]
    path.reverse()
    return dist[target], path


def dijkstra(v: int, edges: list[tuple[int, int, int]], source: int, target: int):
    if has_negative_weights(edges):
        return "negative_weights", None

    import heapq

    adj: list[list[tuple[int, int]]] = [[] for _ in range(v)]
    for u, w, weight in edges:
        adj[u].append((w, weight))

    dist = [10**18] * v
    parent = [-1] * v
    dist[source] = 0
    heap = [(0, source)]

    while heap:
        d, u = heapq.heappop(heap)
        if d != dist[u]:
            continue
        for w, weight in adj[u]:
            nd = d + weight
            if nd < dist[w]:
                dist[w] = nd
                parent[w] = u
                heapq.heappush(heap, (nd, w))

    if dist[target] == 10**18:
        return None, None
    path = []
    current = target
    while current != -1:
        path.append(current)
        current = parent[current]
    path.reverse()
    return dist[target], path


def format_mst_block(mst: list[tuple[int, int, int]]) -> str:
    lines = [
        "Minimum Spanning Tree:",
        "Edge\tWeight",
    ]
    for u, v, weight in mst:
        lines.append(f"{u} - {v}\t{weight}")
    return "\n".join(lines)


def format_path_block(source: int, target: int, distance: int | None, path: list[int] | None) -> str:
    lines = [f"Shortest path from source to vertex {target}:"]
    if distance is None:
        lines.append("No path exists.")
    else:
        lines.append(f"Distance: {distance}")
        lines.append("Path: " + " ".join(map(str, path)))
    return "\n".join(lines)


def write_mst_expected(name: str, graph_file: str) -> None:
    v, edges = load_graph(INPUT_DIR / graph_file)
    kruskal = kruskal_mst(v, edges)
    prim = prim_mst(v, edges)

    content = [
        f"graph: {graph_file}",
        "directed: false",
        "algorithms: Prim, Kruskal",
        "note: MACIERZ, LISTA and LISTA KRAWEDZI should produce the same MST edges (order may differ).",
        "",
        "[Kruskal - expected edges]",
        format_mst_block([(u, v, w) for u, v, w in kruskal]),
        "",
        "[Prim - expected edges]",
        format_mst_block([(u, v, w) for u, v, w in prim]),
        "",
        f"total_weight_kruskal: {sum(w for _, _, w in kruskal)}",
        f"total_weight_prim: {sum(w for _, _, w in prim)}",
    ]
    (OUTPUT_DIR / f"{name}_mst.txt").write_text("\n".join(content) + "\n", encoding="utf-8")


def write_shortest_expected(name: str, graph_file: str, directed: bool, source: int, target: int, algorithm: str) -> None:
    v, edges = load_graph(INPUT_DIR / graph_file)
    if algorithm == "dijkstra":
        distance, path = dijkstra(v, edges, source, target)
        if distance == "negative_weights":
            output_block = DIJKSTRA_NEGATIVE_MSG
        else:
            output_block = format_path_block(source, target, distance, path)
    else:
        distance, path = bellman_ford(v, edges, directed, source, target)
        output_block = format_path_block(source, target, distance, path)

    content = [
        f"graph: {graph_file}",
        f"directed: {str(directed).lower()}",
        f"algorithm: {algorithm}",
        f"source: {source}",
        f"target: {target}",
        "note: MACIERZ, LISTA and LISTA KRAWEDZI should produce the same result.",
        "",
        "[Expected output]",
        output_block,
    ]
    (OUTPUT_DIR / f"{name}_{algorithm}_{source}_{target}.txt").write_text("\n".join(content) + "\n", encoding="utf-8")


def main() -> None:
    OUTPUT_DIR.mkdir(exist_ok=True)

    write_mst_expected("test", "test.txt")
    write_mst_expected("mst_example", "mst_example.txt")

    write_shortest_expected("dijkstra_example", "dijkstra_example.txt", True, 0, 4, "dijkstra")
    write_shortest_expected("bellman_example", "bellman_example.txt", True, 0, 3, "bellman")
    write_shortest_expected("neg_weights", "neg_weights.txt", True, 0, 2, "bellman")
    write_shortest_expected("neg_weights", "neg_weights.txt", True, 0, 2, "dijkstra")
    write_shortest_expected("neg_cycle", "neg_cycle.txt", True, 0, 2, "bellman")
    write_shortest_expected("neg_cycle", "neg_cycle.txt", True, 0, 2, "dijkstra")
    write_shortest_expected("neg_cycle_unreachable", "neg_cycle_unreachable.txt", True, 0, 3, "bellman")
    write_shortest_expected("neg_cycle_unreachable", "neg_cycle_unreachable.txt", True, 0, 3, "dijkstra")
    write_shortest_expected("disconnected", "disconnected.txt", True, 0, 3, "dijkstra")
    write_shortest_expected("disconnected", "disconnected.txt", True, 0, 3, "bellman")

    print(f"Wrote expected results to {OUTPUT_DIR}")


if __name__ == "__main__":
    main()
