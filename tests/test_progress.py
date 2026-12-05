import tempfile
import csv
import unittest
import subprocess
from collections import defaultdict
from unittest.mock import patch
from pathlib import Path
from tools.progress import (
    VerificationError,
    compute_progress,
    extract_function_body,
    render_progress_md,
    render_readme_md,
)
from tests.fixtures import require_private_fixtures


class TestProgress(unittest.TestCase):
    def test_generated_readme_keeps_functional_roadmap_and_safe_analysis_workflow(self):
        readme = render_readme_md(defaultdict(int))
        self.assertIn("docs/functional-status.md", readme)
        self.assertIn("docs/semantic-inventory.md", readme)
        self.assertIn("docs/function-reconstruction-workflow.md", readme)
        self.assertIn("ledger_diff.json", readme)
        self.assertIn("never overwritten", readme)
        self.assertIn("Byte-for-byte identity is not an acceptance requirement", readme)
        self.assertLess(readme.index("## Primary goal"), readme.index("## Reference byte coverage"))

    def test_readme_progress_uses_functions_and_preserves_other_content(self):
        from tools.update_readme_progress import update_readme

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            ledger = root / "functions.csv"
            ledger.write_text(
                "status,category\n"
                "non_matching,ui\n"
                "matching,ui\n"
                "todo,engine\n"
                "matching_span,raw_span\n",
                encoding="utf-8",
            )
            readme = root / "README.md"
            before = "# Project\r\n<!-- progress:start -->\r\n"
            after = "<!-- progress:end -->\r\n\r\n## Existing notes\r\n"
            readme.write_bytes((before + "old\r\n" + after).encode("utf-8"))

            self.assertTrue(update_readme(readme, ledger))
            expected = (
                before
                + "**Functions classified as `non_matching`: 33.33%** (1 / 3).\r\n"
                + after
            ).encode("utf-8")
            self.assertEqual(readme.read_bytes(), expected)
            self.assertFalse(update_readme(readme, ledger))

            with ledger.open("a", encoding="utf-8") as stream:
                stream.write("non_matching,battle\n")
            self.assertTrue(update_readme(readme, ledger))
            self.assertIn(b"50.00%** (2 / 4)", readme.read_bytes())

    def test_readme_progress_rejects_missing_end_marker(self):
        from tools.update_readme_progress import update_readme

        with tempfile.TemporaryDirectory() as tmp:
            readme = Path(tmp) / "README.md"
            original = "# Project\n<!-- progress:start -->\n"
            readme.write_text(original, encoding="utf-8")

            with self.assertRaisesRegex(ValueError, "progress markers"):
                update_readme(readme, Path(tmp) / "functions.csv")
            self.assertEqual(readme.read_text(encoding="utf-8"), original)

    def test_rejects_claimed_function_without_src_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,36,non_matching,crt,__start,src/crt/missing.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaises(VerificationError):
                compute_progress(csv_path, root)

    def test_rejects_claimed_function_without_address_marker_in_src(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src_dir = root / "src" / "crt"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "start.cpp").write_text("void __start() {}\n", encoding="utf-8")
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,36,stub,crt,__start,src/crt/start.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaises(VerificationError):
                compute_progress(csv_path, root)

    def test_rejects_empty_stub_marked_as_non_matching(self):
        """Rigorous verification: empty or trivial stubs cannot be marked non_matching."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src_dir = root / "src" / "test"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "stub.cpp").write_text(
                "// DECOMP_FUNC(0x00100000, 5000)\n"
                "void FakeFunc() {\n"
                "    // Just an empty stub\n"
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,5000,non_matching,test,FakeFunc,src/test/stub.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaises(VerificationError):
                compute_progress(csv_path, root)

    def test_accepts_valid_stub_status(self):
        """Scaffolded stubs marked as 'stub' are valid and counted under stub metrics."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src_dir = root / "src" / "test"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "stub.cpp").write_text(
                "// DECOMP_FUNC(0x00100000, 5000)\n"
                "void FakeFunc() {\n"
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,5000,stub,test,FakeFunc,src/test/stub.cpp\n",
                encoding="utf-8",
            )
            stats = compute_progress(csv_path, root)
            self.assertEqual(stats["stub_functions"], 1)
            self.assertEqual(stats["stub_bytes"], 5000)
            self.assertEqual(stats["decompiled_functions"], 0)
            self.assertEqual(stats["decompiled_bytes"], 0)

    def test_rejects_marker_left_behind_when_first_body_removed(self):
        """A leftover marker must not parse the following function's body."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src_dir = root / "src" / "test"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "removed.cpp").write_text(
                "// First was removed here\n"
                "// DECOMP_FUNC(0x00100000, 64)\n"
                "// DECOMP_FUNC(0x00100040, 64)\n"
                "void Second() {\n"
                "    int value = 1;\n"
                "    (void)value;\n"
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,64,non_matching,test,First,src/test/removed.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaisesRegex(VerificationError, "Could not parse function body"):
                compute_progress(csv_path, root)

    def test_accepts_explicit_asm_alias_for_the_defined_function(self):
        for alias_keyword in ("asm", "__asm__"):
            with self.subTest(alias_keyword=alias_keyword):
                source = (
                    "// DECOMP_FUNC(0x00100000, 64)\n"
                    f'extern "C" void _InternalName() {alias_keyword}("LedgerName");\n'
                    'extern "C" void _InternalName() {\n'
                    "    int value = 1;\n"
                    "    (void)value;\n"
                    "}\n"
                )
                body = extract_function_body(
                    source,
                    "0x00100000",
                    definition_name="LedgerName",
                    expected_size=64,
                )
                self.assertIsNotNone(body)
                self.assertIn("int value = 1;", body)

    def test_rejects_orphan_asm_alias_before_an_unrelated_definition(self):
        source = (
            "// DECOMP_FUNC(0x00100000, 64)\n"
            'extern "C" void _OrphanName() __asm__("LedgerName");\n'
            'extern "C" void OtherFunction() {\n'
            "    int value = 1;\n"
            "    (void)value;\n"
            "}\n"
        )
        self.assertIsNone(
            extract_function_body(
                source,
                "0x00100000",
                definition_name="LedgerName",
                expected_size=64,
            )
        )

    def test_rejects_ledger_name_mentioned_only_in_an_attribute(self):
        source = (
            "// DECOMP_FUNC(0x00100000, 64)\n"
            '[[deprecated("LedgerName spelling pin")]] void ActualName() {\n'
            "    int value = 1;\n"
            "    (void)value;\n"
            "}\n"
        )
        self.assertIsNone(
            extract_function_body(
                source,
                "0x00100000",
                definition_name="LedgerName",
                expected_size=64,
            )
        )

    def test_accepts_exact_ledger_spelling_pin_on_the_definition(self):
        source = (
            "// DECOMP_FUNC(0x00100000, 64)\n"
            '[[deprecated("LedgerName(0x00100000) ledger spelling pin")]] '
            "void ActualName() {\n"
            "    int value = 1;\n"
            "    (void)value;\n"
            "}\n"
        )
        body = extract_function_body(
            source,
            "0x00100000",
            definition_name="LedgerName",
            expected_size=64,
        )
        self.assertIsNotNone(body)

    def test_rejects_orphan_ledger_spelling_pin_before_another_definition(self):
        source = (
            "// DECOMP_FUNC(0x00100000, 64)\n"
            '[[deprecated("LedgerName(0x00100000) ledger spelling pin")]] '
            "void _OrphanName();\n"
            "void OtherFunction() {\n"
            "    int value = 1;\n"
            "    (void)value;\n"
            "}\n"
        )
        self.assertIsNone(
            extract_function_body(
                source,
                "0x00100000",
                definition_name="LedgerName",
                expected_size=64,
            )
        )

    def test_rejects_marker_size_mismatch(self):
        """The DECOMP_FUNC size must match config/functions.csv."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src_dir = root / "src" / "test"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "size.cpp").write_text(
                "// DECOMP_FUNC(0x00100000, 72)\n"
                "void First() {\n"
                "    int value = 1;\n"
                "    (void)value;\n"
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,64,non_matching,test,First,src/test/size.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaises(VerificationError):
                compute_progress(csv_path, root)

    def test_rejects_non_identical_function_marked_as_matching(self):
        """Marking a function matching when its compiled bytes do not match code.bin raises VerificationError."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            code_dir = root / "extracted" / "exefs"
            code_dir.mkdir(parents=True, exist_ok=True)
            code_data = bytearray(0x20000)
            code_dir.joinpath("code.bin").write_bytes(bytes(code_data))

            src_dir = root / "src" / "engine"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "leaf.cpp").write_text(
                "// DECOMP_FUNC(0x0011b838, 24)\n"
                'extern "C" void engine_func_0011b838(char* p) {\n'
                "    *(int*)p = 1234;\n"
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x0011b838,24,matching,engine,engine_func_0011b838,src/engine/leaf.cpp\n",
                encoding="utf-8",
            )
            with self.assertRaises(VerificationError):
                compute_progress(csv_path, root)

    def test_accepts_empty_body_when_it_is_an_exact_matching_return(self):
        """An empty C++ body is complete when it emits the original ``bx lr``."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            code_dir = root / "extracted" / "exefs"
            code_dir.mkdir(parents=True, exist_ok=True)
            code_dir.joinpath("code.bin").write_bytes(bytes.fromhex("1eff2fe1"))

            src_dir = root / "src" / "engine"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "leaf.cpp").write_text(
                "// DECOMP_FUNC(0x00100000, 4)\n"
                'extern "C" void EmptyReturn() {}\n',
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,4,matching,engine,EmptyReturn,src/engine/leaf.cpp\n",
                encoding="utf-8",
            )

            stats = compute_progress(csv_path, root)

        self.assertEqual(stats["matching_functions"], 1)
        self.assertEqual(stats["matching_bytes"], 4)

    def test_exact_raw_span_counts_bytes_without_counting_a_function(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            code_dir = root / "extracted" / "exefs"
            code_dir.mkdir(parents=True)
            code_dir.joinpath("code.bin").write_bytes(bytes.fromhex("1eff2fe1"))

            src_dir = root / "src"
            src_dir.mkdir()
            (src_dir / "span.cpp").write_text(
                "// DECOMP_SPAN(0x00100000, 4)\n"
                'extern "C" __attribute__((naked)) void span_00100000() {\n'
                '    asm volatile(".inst 0xe12fff1e");\n'
                "}\n",
                encoding="utf-8",
            )
            csv_path = root / "functions.csv"
            csv_path.write_text(
                "address,size,status,category,name,src_file\n"
                "0x00100000,4,matching_span,raw_span,span_00100000,src/span.cpp\n",
                encoding="utf-8",
            )

            stats = compute_progress(csv_path, root)

        self.assertEqual(stats["total_functions"], 0)
        self.assertEqual(stats["total_spans"], 1)
        self.assertEqual(stats["matching_functions"], 0)
        self.assertEqual(stats["matching_spans"], 1)
        self.assertEqual(stats["matching_span_bytes"], 4)
        self.assertEqual(stats["matching_bytes"], 4)
        self.assertEqual(stats["matching_byte_percentage"], 100.0)

    def test_real_repo_progress_matches_text_size(self):
        require_private_fixtures(self, Path("extracted/exefs/code.bin"))
        stats = compute_progress(Path("config/functions.csv"), Path("."))
        with Path("config/functions.csv").open(encoding="utf-8", newline="") as stream:
            rows = list(csv.DictReader(stream))
        matching = [r for r in rows if r["status"] == "matching"]
        spans = [r for r in rows if r["status"] == "matching_span"]
        nonmatching = [r for r in rows if r["status"] == "non_matching"]
        claimed = matching + nonmatching
        stubs = [r for r in rows if r["status"] in ("stub", "wip")]
        self.assertEqual(stats["total_bytes"], 0x2FE624)
        self.assertEqual(stats["total_functions"], 10959)
        self.assertEqual(stats["total_explored_functions"], 10959)
        self.assertEqual(stats["total_explored_bytes"], 3139108)
        self.assertEqual(stats["decompiled_functions"], len(claimed))
        self.assertEqual(stats["decompiled_bytes"], sum(int(r["size"]) for r in claimed))
        self.assertEqual(stats["stub_functions"], len(stubs))
        self.assertEqual(stats["stub_bytes"], sum(int(r["size"]) for r in stubs))
        self.assertEqual(stats["matching_functions"], len(matching))
        self.assertEqual(stats["matching_bytes"], sum(int(r["size"]) for r in matching + spans))
        self.assertEqual(stats["matching_spans"], len(spans))
        self.assertEqual(stats["matching_span_bytes"], sum(int(r["size"]) for r in spans))
        self.assertEqual(stats["compiled_functions"], stats["verified_functions"])
        self.assertEqual(stats["compiled_bytes"], stats["verified_bytes"])
        self.assertEqual(stats["compiled_functions"] + stats["draft_functions"], len(nonmatching))
        self.assertEqual(stats["compiled_functions"] + stats["draft_functions"] +
                         stats["matching_functions"], stats["decompiled_functions"])
        self.assertEqual(stats["compiled_bytes"] + stats["draft_bytes"] +
                         stats["matching_bytes"] - stats["matching_span_bytes"],
                         stats["decompiled_bytes"])
        for category, info in stats["categories"].items():
            category_rows = [r for r in rows if r["category"] == category]
            exact_rows = [r for r in category_rows if r["status"] == "matching"]
            span_rows = [r for r in category_rows if r["status"] == "matching_span"]
            self.assertEqual(info["total_bytes"], sum(int(r["size"]) for r in category_rows))
            self.assertEqual(info["matching_funcs"], len(exact_rows))
            self.assertEqual(info["matching_bytes"],
                             sum(int(r["size"]) for r in exact_rows + span_rows))
            self.assertEqual(info["matching_spans"], len(span_rows))
            self.assertEqual(info["matching_span_bytes"], sum(int(r["size"]) for r in span_rows))

    def _nonmatching_project(self, root):
        src = root / "src" / "function.cpp"
        src.parent.mkdir()
        src.write_text(
            "// DECOMP_FUNC(0x00100000, 64)\n"
            'extern "C" int Example(int x) { return x + 1; }\n',
            encoding="utf-8",
        )
        ledger = root / "functions.csv"
        ledger.write_text(
            "address,size,status,category,name,src_file\n"
            "0x00100000,64,non_matching,test,Example,src/function.cpp\n",
            encoding="utf-8",
        )
        return src, ledger

    def test_progress_refreshes_objects_and_rejects_compilation_failure(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src, ledger = self._nonmatching_project(root)
            obj = root / "build/obj/armv6k/function.o"
            obj.parent.mkdir(parents=True)
            obj.touch()  # Even an existing object must go through freshness checking.
            with patch("tools.progress.ensure_tu_armv6k", return_value=subprocess.CompletedProcess([], 1, "", "bad header")) as ensure:
                with self.assertRaisesRegex(VerificationError, "Compilation failed.*bad header"):
                    compute_progress(ledger, root)
                ensure.assert_called_once_with(src, obj, repo_root=root.resolve())

    def test_compiled_coverage_is_not_reported_as_verified_logic(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _, ledger = self._nonmatching_project(root)
            obj = root / "build/obj/armv6k/function.o"
            obj.parent.mkdir(parents=True)
            obj.touch()
            with patch("tools.progress.ensure_tu_armv6k", return_value=subprocess.CompletedProcess([], 0, "", "")), patch("tools.progress.extract_elf_functions", return_value={"Example": (bytes(16), set())}):
                stats = compute_progress(ledger, root)
            self.assertEqual(stats["compiled_functions"], 1)
            self.assertEqual(stats["matching_functions"], 0)
            self.assertEqual(stats["categories"]["test"]["compiled_funcs"], 1)
            for report in (render_progress_md(stats), render_readme_md(stats)):
                self.assertIn("Compiled Coverage", report)
                self.assertIn("logic unverified", report)
                self.assertNotIn("Verified Logic", report)
                self.assertNotIn("object code verified against disassembly", report)


if __name__ == "__main__":
    unittest.main()
