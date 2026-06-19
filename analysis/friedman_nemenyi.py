"""
Friedman test + Nemenyi post-hoc for SDiZO benchmark results.

Tasks are grouped by problem type:
  - MST: Prim + Kruskal (undirected)
  - SSSP: Dijkstra + Bellman–Ford (directed, point-to-point / single-source)

Each algorithm–representation pair is a separate model (e.g. prim_list, kruskal_edge).
Critical-difference diagrams use scikit-posthocs built-in plotting.
"""

from __future__ import annotations

import argparse
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from scipy import stats

import scikit_posthocs as sp

SUFFIXES = ["list", "matrix", "edge"]

TASK_GROUPS = {
    "mst": {
        "label": "MST (Prim + Kruskal)",
        "algorithms": ["prim", "kruskal"],
    },
    "sssp": {
        "label": "SSSP (Dijkstra + Bellman–Ford)",
        "algorithms": ["dijkstra", "bellman"],
    },
}

ALGO_LABELS = {
    "prim": "Prim",
    "kruskal": "Kruskal",
    "dijkstra": "Dijkstra",
    "bellman": "Bellman–Ford",
}

REP_LABELS = {
    "list": "lista sąsiedztwa",
    "matrix": "macierz incydencji",
    "edge": "lista krawędzi",
}

METRIC_GROUPS = {
    "time": ("Czas [ms]", "time_{}"),
    "mem_structure": ("Pamięć struktury [B]", "mem_{}"),
    "mem_total": ("Pamięć całkowita [B]", "mem_total_{}"),
    "comparisons": ("Porównania", "cmp_{}"),
    "edge_accesses": ("Dostępy do krawędzi", "edge_acc_{}"),
    "relaxations": ("Relaksacje", "relax_{}"),
    "heap_ops": ("Operacje na kopcu", "heap_{}"),
    "total_ops": ("Operacje łącznie", "ops_{}"),
}


def model_id(algo: str, suffix: str) -> str:
    return f"{algo}_{suffix}"


def model_label(algo: str, suffix: str) -> str:
    return f"{ALGO_LABELS[algo]} — {REP_LABELS[suffix]}"


def load_results(txt_dir: Path) -> dict[str, pd.DataFrame]:
    data = {}
    for group in TASK_GROUPS.values():
        for algo in group["algorithms"]:
            path = txt_dir / f"{algo}.txt"
            df = pd.read_csv(path, sep=r"\s+")
            df["block"] = df["size"].astype(str) + "_" + df["density"].astype(str)
            data[algo] = df
    return data


def build_group_matrix(
    data: dict[str, pd.DataFrame],
    algorithms: list[str],
    metric_pattern: str,
) -> tuple[np.ndarray, list[str], list[str]]:
    """Stack algo×rep columns; rows are aligned blocks."""
    ref = data[algorithms[0]]
    blocks = ref["block"].tolist()
    labels: list[str] = []
    model_ids: list[str] = []
    columns: list[np.ndarray] = []

    for algo in algorithms:
        df = data[algo]
        if list(df["block"]) != blocks:
            raise ValueError(f"Block mismatch for {algo} vs {algorithms[0]}")
        for suffix in SUFFIXES:
            labels.append(model_label(algo, suffix))
            model_ids.append(model_id(algo, suffix))
            columns.append(df[metric_pattern.format(suffix)].to_numpy(dtype=float))

    return np.column_stack(columns), labels, model_ids


def friedman_test(values: np.ndarray) -> tuple[float, float]:
    n_blocks, k = values.shape
    if n_blocks < 2:
        return float("nan"), float("nan")
    if np.allclose(values, values[:, [0]]):
        return 0.0, 1.0
    stat, p = stats.friedmanchisquare(*[values[:, i] for i in range(k)])
    return float(stat), float(p)


def average_ranks(values: np.ndarray) -> np.ndarray:
    n_blocks, k = values.shape
    ranks = np.zeros((n_blocks, k), dtype=float)
    for i in range(n_blocks):
        ranks[i, :] = stats.rankdata(values[i, :], method="average")
    return ranks.mean(axis=0)


def nemenyi_cd(k: int, n: int, alpha: float = 0.05) -> float:
    q_table = {
        0.05: {3: 2.343, 4: 2.569, 5: 2.728, 6: 2.850, 7: 2.948, 8: 3.031},
        0.01: {3: 2.911, 4: 3.113, 5: 3.255, 6: 3.364, 7: 3.452, 8: 3.526},
    }
    q = q_table[alpha][k]
    return q * np.sqrt(k * (k + 1) / (6.0 * n))


def analyze_task_group(
    task_id: str,
    task_info: dict,
    data: dict[str, pd.DataFrame],
    metric_name: str,
    metric_pattern: str,
    alpha: float,
    cd_dir: Path,
) -> dict:
    algorithms = task_info["algorithms"]
    values, labels, mids = build_group_matrix(data, algorithms, metric_pattern)
    n_blocks, k = values.shape

    stat, p = friedman_test(values)
    avg_r = average_ranks(values)
    cd = nemenyi_cd(k, n_blocks, alpha)

    pivot = pd.DataFrame(values, columns=labels)
    sig_matrix = sp.posthoc_nemenyi_friedman(pivot)
    ranks = pd.Series(avg_r, index=labels)
    hue = pd.Series(
        {label: ALGO_LABELS[algo] for algo in algorithms for label in [model_label(algo, s) for s in SUFFIXES]},
        name="algorithm",
    )

    fig_h = 2.5 + 0.32 * k
    fig, ax = plt.subplots(figsize=(10, fig_h))
    sp.critical_difference_diagram(
        ranks,
        sig_matrix,
        cd=cd,
        alpha=alpha,
        ax=ax,
        hue=hue,
        label_props={"fontsize": 8},
    )
    metric_title, _ = METRIC_GROUPS[metric_name]
    ax.set_title(
        f"{task_info['label']} — {metric_title}\n"
        f"Friedman p = {p:.4e}, Nemenyi CD = {cd:.3f} (k={k} models)",
        fontsize=10,
        pad=12,
    )
    fig.tight_layout()
    out_path = cd_dir / task_id / f"{metric_name}.png"
    out_path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_path, dpi=150, bbox_inches="tight")
    plt.close(fig)

    means = values.mean(axis=0)
    model_stats = {}
    for i, mid in enumerate(mids):
        model_stats[mid] = {
            "label": labels[i],
            "mean": float(means[i]),
            "avg_rank": float(avg_r[i]),
        }

    return {
        "task": task_id,
        "metric": metric_name,
        "n_blocks": n_blocks,
        "n_models": k,
        "friedman_chi2": stat,
        "friedman_p": p,
        "significant": p < alpha,
        "nemenyi_cd": cd,
        "models": model_stats,
        "pairwise_p": sig_matrix,
        "cd_plot": str(out_path),
    }


def format_pairwise(pairwise: pd.DataFrame) -> str:
    lines = ["    Pairwise Nemenyi p-values:"]
    treatments = list(pairwise.columns)
    for i, a in enumerate(treatments):
        for b in treatments[i + 1 :]:
            p = pairwise.loc[a, b]
            lines.append(f"      {a} vs {b}: p = {p:.4g}")
    return "\n".join(lines)


def run_analysis(txt_dir: Path, alpha: float, output_dir: Path) -> None:
    data = load_results(txt_dir)
    output_dir.mkdir(parents=True, exist_ok=True)
    cd_dir = output_dir / "cd_diagrams"

    summary_rows = []
    report_lines = [
        f"Friedman + Nemenyi per task group (alpha = {alpha:.2f})",
        "MST task: Prim + Kruskal (6 models).",
        "SSSP task: Dijkstra + Bellman–Ford (6 models).",
        "Models: algorithm–representation pairs (e.g. prim_list, kruskal_edge).",
        "Blocks: 20 configurations (5 sizes × 4 densities).",
        "Lower average rank = better.",
        f"CD diagrams: {cd_dir}",
        "",
    ]

    for task_id, task_info in TASK_GROUPS.items():
        report_lines.append("=" * 72)
        report_lines.append(task_info["label"].upper())
        report_lines.append("=" * 72)

        for metric_name, (_, pattern) in METRIC_GROUPS.items():
            result = analyze_task_group(
                task_id, task_info, data, metric_name, pattern, alpha, cd_dir
            )

            row = {
                "task": task_id,
                "metric": metric_name,
                "n_blocks": result["n_blocks"],
                "n_models": result["n_models"],
                "friedman_chi2": result["friedman_chi2"],
                "friedman_p": result["friedman_p"],
                "significant": result["significant"],
                "nemenyi_cd": result["nemenyi_cd"],
                "cd_plot": result["cd_plot"],
            }
            for mid, mstat in result["models"].items():
                row[f"{mid}_mean"] = mstat["mean"]
                row[f"{mid}_avg_rank"] = mstat["avg_rank"]
            summary_rows.append(row)

            sig = "***" if result["significant"] else "ns"
            report_lines.append("")
            report_lines.append(f"--- {metric_name} ---")
            report_lines.append(
                f"  Friedman: chi2 = {result['friedman_chi2']:.4f}, "
                f"p = {result['friedman_p']:.4e} [{sig}]"
            )
            report_lines.append(f"  Nemenyi CD = {result['nemenyi_cd']:.4f}")
            report_lines.append(f"  CD diagram: {result['cd_plot']}")
            for mid, mstat in sorted(
                result["models"].items(), key=lambda x: x[1]["avg_rank"]
            ):
                report_lines.append(
                    f"  {mid}: mean = {mstat['mean']:.4g}, "
                    f"avg rank = {mstat['avg_rank']:.3f} ({mstat['label']})"
                )
            report_lines.append(format_pairwise(result["pairwise_p"]))

    summary_df = pd.DataFrame(summary_rows)
    summary_path = output_dir / "friedman_nemenyi_summary.csv"
    summary_df.to_csv(summary_path, index=False)

    report_path = output_dir / "friedman_nemenyi_report.txt"
    report_path.write_text("\n".join(report_lines), encoding="utf-8")

    print("\n".join(report_lines))
    print()
    print(f"Summary CSV: {summary_path}")
    print(f"Full report: {report_path}")
    print(f"CD diagrams: {cd_dir}")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Friedman + Nemenyi per task group with CD diagrams (scikit-posthocs)"
    )
    parser.add_argument(
        "--txt-dir",
        type=Path,
        default=Path(__file__).resolve().parent.parent / "txt_files",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path(__file__).resolve().parent / "output",
    )
    parser.add_argument("--alpha", type=float, default=0.05)
    args = parser.parse_args()
    run_analysis(args.txt_dir, args.alpha, args.output_dir)


if __name__ == "__main__":
    main()
