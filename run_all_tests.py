#!/usr/bin/env python3
"""
Top-level test runner for papilio_wishbone_bram library.

Runs all simulation tests in tests/sim/.
Hardware tests are not included as BRAM requires integrated testing
with a Wishbone master (papilio_wishbone_bus).

Usage:
    python run_all_tests.py
"""
import sys
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIM_TESTS = HERE / 'tests' / 'sim' / 'run_all_sims.py'

def main():
    print("=" * 60)
    print("Running papilio_wishbone_bram Test Suite")
    print("=" * 60)
    
    if not SIM_TESTS.exists():
        print(f"ERROR: Simulation tests not found at {SIM_TESTS}")
        return 1
    
    print("\n[1/1] Running simulation tests...")
    print("-" * 60)
    
    try:
        result = subprocess.run(
            [sys.executable, str(SIM_TESTS)],
            cwd=SIM_TESTS.parent,
            check=False
        )
        
        if result.returncode != 0:
            print(f"\nSimulation tests FAILED (exit code {result.returncode})")
            return result.returncode
        
        print("\nSimulation tests PASSED")
        
    except Exception as e:
        print(f"\nERROR running simulation tests: {e}")
        return 2
    
    print("\n" + "=" * 60)
    print("All tests PASSED")
    print("=" * 60)
    
    return 0

if __name__ == '__main__':
    sys.exit(main())
