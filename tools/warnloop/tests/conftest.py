import os
from pathlib import Path

_go_bin = Path.home() / "opt" / "go" / "bin"
if _go_bin.is_dir():
    os.environ["PATH"] = f"{_go_bin}{os.pathsep}{os.environ.get('PATH', '')}"