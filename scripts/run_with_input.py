"""usage: run_with_input.py <input> <script>

debugpy から stdin をリダイレクトして実行する.
"""

import runpy
import sys
from pathlib import Path


def main() -> None:
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    input_path, script = sys.argv[1], sys.argv[2]
    sys.argv = [script]
    sys.path[0] = str(Path(script).resolve().parent)
    with open(input_path, encoding="utf-8") as f:
        sys.stdin = f
        runpy.run_path(script, run_name="__main__")


if __name__ == "__main__":
    main()
