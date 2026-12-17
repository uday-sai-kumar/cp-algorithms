"""Run the implementations, compare guide outputs, and check published links."""

import ast
from html.parser import HTMLParser
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from urllib.parse import unquote, urlsplit

from build_site import ROOT, guide_sections, guide_sources, implementations, upstream_catalog


class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.targets = []

    def handle_starttag(self, tag, attrs):
        for attribute, value in attrs:
            if attribute in ("href", "src") and value is not None:
                self.targets.append(value)


def check_links():
    docs = ROOT / "docs"
    pages = sorted(docs.rglob("*.html"))
    for page in pages:
        parser = Links()
        parser.feed(page.read_text(encoding="utf-8"))
        parser.close()
        for target in parser.targets:
            location = urlsplit(target)
            if location.scheme or location.netloc or not location.path:
                continue
            link = (page.parent / unquote(location.path)).resolve()
            if not link.is_relative_to(docs) or not link.is_file():
                raise RuntimeError(f"Broken local link in {page.relative_to(docs)}: {target}")
    print(f"Checked local file links in {len(pages)} pages.", flush=True)


def check_python():
    python_files = [*ROOT.glob("python/**/*.py"), *ROOT.glob("guide/python/*.py")]
    for path in python_files:
        ast.parse(path.read_text(encoding="utf-8"), filename=str(path), feature_version=(3, 10))
    env = os.environ.copy()
    env["PYTHONPATH"] = str(ROOT / "python")
    for directory in sorted((ROOT / "tests").iterdir()):
        if directory.is_dir() and list(directory.glob("test_*.py")):
            subprocess.run([sys.executable, "-m", "unittest", "discover", "-s", str(directory)],
                           env=env, check=True, cwd=ROOT)
    print(f"Verified Python 3.10 syntax in {len(python_files)} modules and lessons.", flush=True)


def check_native_and_guide(temp):
    compiler = os.environ.get("CXX", "c++")
    flags = [compiler, "-std=c++23", "-Wall", "-Wextra", "-Werror", "-pedantic", "-I", str(ROOT / "cpp")]
    headers = sorted(ROOT.glob("cpp/**/*.hpp"))
    for path in headers:
        # A standalone include catches accidental reliance on another header's includes.
        source = f'#include "{path.relative_to(ROOT / "cpp").as_posix()}"\n'
        subprocess.run([*flags, "-x", "c++", "-fsyntax-only", "-"], input=source, text=True, check=True)
    for path in sorted(ROOT.glob("tests/**/test_*.cpp")):
        binary = temp / path.stem
        subprocess.run([*flags, str(path), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True, timeout=30)
    count = 0
    for _, lessons in guide_sections():
        for entry in lessons:
            key = entry["id"]
            binary = temp / key
            sources = guide_sources(entry)
            subprocess.run([*flags, "-pthread", str(ROOT / sources["cpp"]), "-o", str(binary)], check=True)
            expected = entry["output"]
            demo = entry.get("input", "")
            for command in ([str(binary)], [sys.executable, str(ROOT / sources["python"])]):
                result = subprocess.run(command, input=demo, text=True, capture_output=True, check=True, timeout=10)
                if result.stdout != expected:
                    raise AssertionError(f"{key}: expected {expected!r}, got {result.stdout!r}")
            count += 1
    print(f"Verified {len(headers)} standalone C++23 headers and output parity for {count} guide lessons.", flush=True)


def main():
    subprocess.run([sys.executable, str(ROOT / "tools/build_site.py"), "--check"], cwd=ROOT, check=True)
    _, articles = upstream_catalog()
    topics = implementations(articles)
    covered = {path for topic in topics for path in topic["upstream"]}
    missing = articles.keys() - covered
    if missing:
        raise RuntimeError("Missing paired topic pages: " + ", ".join(sorted(missing)))
    print(f"Verified {len(topics)} paired pages map to all {len(articles)} indexed upstream topics.", flush=True)
    check_links()
    check_python()
    with tempfile.TemporaryDirectory(prefix="cp-algorithm-tests-") as temp:
        check_native_and_guide(Path(temp))


if __name__ == "__main__":
    main()
