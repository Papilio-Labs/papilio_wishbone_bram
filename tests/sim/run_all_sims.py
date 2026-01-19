"""Run simulations for papilio_wishbone_bram using the repository's papilio_dev_tools scripts.

This script will prefer a local `libs/papilio_dev_tools/scripts/run_sim.py` script
to ensure the repository-managed simulation environment is used (recommended).
If not found, it prints guidance to install `papilio_dev_tools` from pip.
"""
import sys
import glob
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve()
GATEWARE_DIR = HERE.parents[2] / 'gateware'
SIM_DIR = HERE

def find_local_runner():
    # Walk up to workspace root searching for libs/papilio_dev_tools/scripts/run_sim.py
    p = HERE
    for _ in range(8):
        candidate = p / 'libs' / 'papilio_dev_tools' / 'scripts' / 'run_sim.py'
        if candidate.exists():
            return candidate
        if p.parent == p:
            break
        p = p.parent
    return None

def main():
    verilog_files = list(map(str, GATEWARE_DIR.glob('*.v')))
    tb_files = list(map(str, SIM_DIR.glob('tb_*.v')))

    runner = find_local_runner()
    if runner:
        cmd = [sys.executable, str(runner)] + tb_files + verilog_files
        print('Invoking local papilio_dev_tools runner:', ' '.join(cmd))
        try:
            res = subprocess.run(cmd, check=False)
            return res.returncode
        except Exception as e:
            print('Error running local runner:', e)
            return 4

    print('Local papilio_dev_tools runner not found.')
    print('To run simulations install papilio_dev_tools or add the repository-local tools.')
    print('Suggested commands:')
    print('  pip install papilio_dev_tools')
    print('  python tests/sim/run_all_sims.py')
    return 2

if __name__ == '__main__':
    sys.exit(main())
