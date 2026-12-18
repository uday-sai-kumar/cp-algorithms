# CP Algorithms in C++23 and Python

A competitive programming reference with the complete indexed CP-Algorithms
article collection, paired implementations, and a combined language guide.

| Start here | What it contains |
| --- | --- |
| [Algorithm implementations](docs/implementations.html) | C++23 and Python source, input contracts, and complexity |
| [Topic catalog](docs/catalog.html) | The upstream topic order and full articles with embedded code |
| [Language guide](docs/guide.html) | C++23 and Python from setup through standard libraries, generic programming, systems, and testing |
| [Language cheat sheet](docs/cheatsheets/language.html) | Searchable C++23 and Python syntax, containers, and standard-library idioms |
| [Algorithms cheat sheet](docs/cheatsheets/algorithms.html) | Contest templates, time and space costs, and an index into the local implementations |
| [C++23 headers](cpp/) and [Python modules](python/) | The reusable source behind the paired pages |

Every reference article includes C++23 and Python tabs below the explanation.
Where both approaches are useful, the selected tab stacks the iterative and
recursive versions and links to **Complete source** for shared helpers.
Some examples focus on one technique inside a broader article or use a simpler
variant with documented complexity.

Guide chapters explain concepts and tradeoffs in place, then show a runnable
program in both languages with expected output and solved exercises. Select
**Compare** to see the programs together or use a language tab for a full-width
view. The guide remembers the selected view in the browser.

## Use the code

The Python examples use Python 3.10+ and its standard library. Add the
repository's Python source directory to the module search path.

~~~sh
PYTHONPATH=python python3 -m unittest discover -s tests/geometry
~~~

The C++ files are headers. Use the C++23 mode and make the C++ source directory
an include path. For example, a contest program can include
`geometry/points.hpp` and call `cp::segments_intersect`.

~~~sh
c++ -std=c++23 -O2 -Icpp tests/geometry/test_geometry.cpp -o /tmp/cp-geometry-test
/tmp/cp-geometry-test
~~~

When an example imports a neighboring module or includes a neighboring header,
keep that dependency with it. Each topic page describes its input assumptions
and C++ arithmetic bounds. Review those bounds before copying a routine into
a submission.

## Preview and check

The repository contains the generated site. Start a local preview and open
`http://127.0.0.1:8000/`.

~~~sh
python3 -m http.server --bind 127.0.0.1 --directory docs 8000
~~~

Install the pinned Markdown renderer and syntax highlighter in a virtual
environment to regenerate the paired pages, guide, and reference articles.

~~~sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r tools/requirements-docs.txt
python tools/build_site.py
python tools/build_reference.py
~~~

Run `python tools/build_reference.py --check` and `python tools/check.py` in
that environment to verify the generated site, run both test suites, compile
the headers independently, and compare the example output across languages.
Set `CXX` to select the C++ compiler.

The cheat-sheet pages link to separate C++23 and Python PDFs and a combined A4
edition with both languages side by side. To regenerate the separate editions
from the card data, install ReportLab in the docs environment and run
`python tools/build_cheat_pdfs.py`.

## Enable GitHub Pages

Open [Settings → Pages](https://github.com/uday-sai-kumar/cp-algorithms/settings/pages).
Under **Build and deployment**, choose **Deploy from a branch**, select
`main` and `/docs`, then save. GitHub Pages serves the committed site files.
The generated root page also works with an existing `main` and `/(root)`
configuration and links into the same documentation.

## Credits and license

The upstream article and figure snapshot is from
[CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/tree/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src).
It includes translated material originating at [e-maxx.ru](https://e-maxx.ru/algo/).
This project preserves the article source and adds adapted navigation, a separate
rendered site, original C++23 and Python implementations, and a language guide.
Each article links to the original publication and the upstream source.

The project uses [CC BY-SA 4.0](LICENSE). MathJax 3.2.2 is distributed under its
[Apache 2.0 license](docs/reference/static/MATHJAX-LICENSE.txt).
