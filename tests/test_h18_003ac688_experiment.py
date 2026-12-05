import tempfile
import unittest
from pathlib import Path
from tools.h18_003ac688_experiment import FUNC, ROOT, run

class TestH18003ac688Experiment(unittest.TestCase):
    def test_setter_differential_and_negative_controls(self):
        with tempfile.TemporaryDirectory() as temp:
            result = run(ROOT / "extracted/exefs/code.bin", Path(temp), seed=19, cases=8)
        self.assertEqual(result["address"], hex(FUNC))
        self.assertTrue(result["passed"])
        self.assertEqual(result["direct"]["cases"], 8)
        self.assertTrue(all(x["detected"] for x in result["negative_controls"]))

if __name__ == "__main__": unittest.main()
