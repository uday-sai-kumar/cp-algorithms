def describe(stage: str) -> str:
    match stage:
        case "compile" | "runtime":
            return f"mode={stage}"
        case _:
            raise ValueError(f"unknown stage {stage!r}")


if __name__ == "__main__":
    for stage in ("compile", "runtime"):
        print(describe(stage))
