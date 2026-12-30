import re
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[4]
NAME = 'chromium-discarded-page-lets-go.patch'
PATCH = REPO / 'engine/patches' / NAME
SERIES = REPO / 'engine/patches/series'
FIXTURE = Path(__file__).resolve().parent / 'fixtures/discarded-page'
BLINK = Path('third_party/blink/renderer')
SOURCES = [BLINK / 'core/loader/history_item.cc', BLINK / 'bindings/core/v8/script_controller.cc']
COMPILER = shutil.which('clang++') or shutil.which('g++')


@unittest.skipUnless(COMPILER and shutil.which('git'), 'requires a C++ compiler and git')
class DiscardedPageLetsGoTests(unittest.TestCase):
    def discard(self, patched):
        with tempfile.TemporaryDirectory(prefix='ardia-discarded-page-') as directory:
            root = Path(directory)
            shutil.copytree(FIXTURE, root, dirs_exist_ok=True)
            if patched:
                applied = subprocess.run(['git', 'apply', '--whitespace=nowarn', str(PATCH)], cwd=root,
                                         capture_output=True, text=True, timeout=30)
                self.assertEqual(applied.returncode, 0, applied.stderr)
            for source in SOURCES:
                for name in re.findall(r'^#include "(third_party/[^"]+)"', (root / source).read_text(), re.M):
                    header = root / name
                    if not header.exists():
                        header.parent.mkdir(parents=True, exist_ok=True)
                        header.write_text('')
            built = subprocess.run([COMPILER, '-std=c++20', '-I', str(root), '-o', str(root / 'discard'),
                                    str(root / 'driver.cc'), *(str(root / source) for source in SOURCES)],
                                   capture_output=True, text=True, timeout=300)
            self.assertEqual(built.returncode, 0, built.stderr[:4000])
            ran = subprocess.run([str(root / 'discard')], capture_output=True, text=True, timeout=30)
            self.assertEqual(ran.returncode, 0, ran.stderr)
        return ran.stdout.splitlines()

    def test_a_slept_page_is_freed_and_its_fields_are_kept(self):
        self.assertEqual(self.discard(patched=True), [
            'form alive=0 [typed] [written on pagehide]',
            'restored-only alive=0 [restored]',
            'no-history alive=0 [restored]',
        ])

    def test_chromium_alone_keeps_a_slept_page_with_a_form(self):
        self.assertEqual(self.discard(patched=False)[0], 'form alive=1 [typed] [written on pagehide]')


class SeriesTests(unittest.TestCase):
    def test_every_platform_applies_the_patch(self):
        steps = [line.split() for line in SERIES.read_text().splitlines() if NAME in line]
        self.assertEqual(steps, [['chromium', NAME]])


if __name__ == '__main__':
    unittest.main()
