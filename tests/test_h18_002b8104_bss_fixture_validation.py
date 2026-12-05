"""Assertions for the private 0x002b8104 BSS-fixture validation report."""
import json
import os
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REPORT = Path(os.environ.get(
    "H18_002B8104_REPORT",
    ROOT / "build/agent-work/batch-h18-001/h18-002b8104-bss-fixture-validation/run-001/differential.json",
))


class BssFixtureValidationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not REPORT.is_file():
            raise AssertionError(f"Run tools/h18_002b8104_bss_fixture_validation.py first: {REPORT}")
        cls.report = json.loads(REPORT.read_text(encoding="utf-8"))

    def test_original_candidate_and_oracle_agree_for_all_cases(self):
        self.assertEqual(self.report["case_count"], 26)
        self.assertIsNone(self.report["first_failure"])
        self.assertTrue(all(case["pass"] for case in self.report["cases"]))
        for case in self.report["cases"]:
            self.assertEqual(case["original"], case["candidate"], case["case"])
            self.assertEqual(case["candidate"], case["expected"], case["case"])

    def test_significant_indices_and_table_uniqueness(self):
        fixture = self.report["fixture"]
        self.assertEqual(fixture["indices"], [0, 1, 126, 127, 254, 255])
        self.assertTrue(fixture["exp_table_distinct_nonzero"])
        self.assertTrue(fixture["color_table_distinct_nonzero"])
        self.assertTrue(fixture["zero_baseline"])

    def test_negative_controls_are_detected(self):
        controls = self.report["negative_controls"]
        self.assertTrue(controls["table_entry_mutation_detected"])
        self.assertTrue(controls["packing_mutant_rejected"])
        self.assertTrue(controls["signed_value_mutant_rejected"])

    def test_negative_bit_patterns_match_under_distinct_nonzero_tables(self):
        required = {
            "negative_zero": "0x80000000",
            "negative_finite": "0xbf000000",
            "negative_subnormal": "0x80000001",
            "negative_infinity": "0xff800000",
            "negative_nan": "0xffc12345",
        }
        selected = [case for case in self.report["cases"]
                    if case["fixture"] == "distinct_nonzero" and case["case"] in required]
        self.assertEqual({case["case"] for case in selected}, set(required))
        for case in selected:
            with self.subTest(case=case["case"]):
                self.assertEqual(case["input_bits"][0], required[case["case"]])
                self.assertTrue(case["pass"])
                self.assertEqual(case["original"], case["candidate"])
                self.assertEqual(case["candidate"], case["expected"])


if __name__ == "__main__":
    unittest.main()
