import json
import pathlib
import subprocess
import sys
from pathlib import Path, PosixPath

import yaml

SCRIPT_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = Path(__file__).resolve().parents[2]

UNITTEST_DIR = PROJECT_ROOT / "tests" / "unit"
UNITTEST_BUILD_DIR = PROJECT_ROOT / "build" / "tests" / "unit"

# Required files from the testing framework itself
SRC_UNITY = PROJECT_ROOT / "third-party/unity/src/unity.c"


def main():
  # Search for all yaml files under unit tests, make it a list of PosixPath objs
  testfiles: list[Path] = list(pathlib.Path(UNITTEST_DIR).rglob("*.yaml"))

  # For all the yaml files specs
  for testfile in testfiles:
    # read the yaml file
    with open(testfile, "r") as f:
      # turn it into python data structures
      data = yaml.load(f, Loader=yaml.SafeLoader)

      # find the list of all the production code files we want to test
      src_totest: list[str] = data["src_totest"]
      src_testprogram: str = data["src_testprogram"]  # only one

      # find out relative to unit test eg tests/unit/kernel/test_list.c will
      # become kernel/test
      relative_path = testfile.relative_to(UNITTEST_DIR)
      # this will be the full path to the binary without extensions
      binary = UNITTEST_BUILD_DIR / relative_path.with_suffix("")
      print(binary)

      # create folders for the binary
      binary.parent.mkdir(parents=True, exist_ok=True)

      # Build the list of command line arguments
      # fmt:off
      cmd: list[str] = [
        "gcc",
        "-Wall",
        "-Wextra",
        "-I.",            # include directory
        *src_totest,      # sources from production code
        src_testprogram,  # sources from the script running the test
        str(SRC_UNITY),   # sources from the testing framework itself
        "-o",             # output
        str(binary),      # binary directory
      ]
      # fmt:on

      # compile
      compile_result = subprocess.run(cmd, cwd=PROJECT_ROOT, check=False)

      # run
      if compile_result.returncode == 0:
        subprocess.run([str(binary)], check=False)
      else:
        print(
          f"[ERROR] Compilation return code {compile_result.returncode},"
          " test not run."
        )


if __name__ == "__main__":
  main()
