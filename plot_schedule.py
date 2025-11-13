
#!/usr/bin/env python3
"""Convert schedule_log.csv into a simple Gantt chart image."""

import sys
from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd


def load_events(csv_path: Path) -> pd.DataFrame:
    if not csv_path.exists():
        sys.exit(f"Input file '{csv_path}' does not exist. Run the scheduler first.")
    try:
        df = pd.read_csv(csv_path)
    except Exception as exc:  # pragma: no cover - CLI tool
        sys.exit(f"Failed to parse '{csv_path}': {exc}")
    required = {"time", "process", "event"}
    if not required.issubset(df.columns):
        sys.exit(f"CSV must contain columns {sorted(required)}")
    return df.sort_values("time").reset_index(drop=True)


def build_segments(events: pd.DataFrame):
    segments = []
    inflight = {}
    for _, row in events.iterrows():
        time = int(row["time"])
        process = str(row["process"])
        event = str(row["event"]).lower()
        if event in {"start", "resume"}:
            inflight[process] = time
        elif event == "finish" and process in inflight:
            segments.append({
                "process": process,
                "start": inflight.pop(process),
                "end": time,
            })
    return segments


def plot_segments(segments, csv_path: Path):
    if not segments:
        sys.exit("No execution segments found. Did any process finish?")

    processes = sorted({seg["process"] for seg in segments})
    ypos = {proc: idx for idx, proc in enumerate(processes)}

    fig, ax = plt.subplots(figsize=(9, max(3, 0.6 * len(processes))))
    for segment in segments:
        duration = segment["end"] - segment["start"]
        ax.barh(
            ypos[segment["process"]],
            duration,
            left=segment["start"],
            height=0.4,
            edgecolor="black",
            color="#4C72B0",
        )
    ax.set_xlabel("Time")
    ax.set_ylabel("Process")
    ax.set_yticks(list(ypos.values()), processes)
    ax.set_title(f"CPU Schedule: {csv_path}")
    ax.grid(axis="x", linestyle="--", alpha=0.4)
    fig.tight_layout()

    output = csv_path.with_name(csv_path.stem + "_plot.png")
    fig.savefig(output, dpi=200)
    print(f"Gantt chart saved to {output}")
    try:
        plt.show()
    except Exception:
        pass


def main():
    if len(sys.argv) != 2:
        sys.exit("Usage: plot_schedule.py <logs/schedule_log.csv>")
    csv_path = Path(sys.argv[1]).resolve()
    events = load_events(csv_path)
    segments = build_segments(events)
    plot_segments(segments, csv_path)


if __name__ == "__main__":
    main()
