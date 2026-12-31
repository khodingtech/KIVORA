"""For a Python product packaged as an EXE in the installation root."""
from pathlib import Path
import subprocess
import sys

def active() -> bool:
    helper = Path(sys.executable).resolve().with_name('KivoraAccess.exe')
    try:
        result = subprocess.run([str(helper), '--check'], timeout=10, check=False)
        return result.returncode == 0
    except (OSError, subprocess.TimeoutExpired):
        return False

if __name__ == '__main__':
    raise SystemExit(0 if active() else 1)
