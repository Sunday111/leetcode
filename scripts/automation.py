#!/usr/bin/python3

from pathlib import Path
import shutil
import argparse
import re
import json
import sys
import leetcode_fetch
from preprocess_cpp import preprocess_cpp

SCRIPTS_DIR = Path(__file__).parent.resolve()
ROOT_DIR = SCRIPTS_DIR.parent
CODE_DIR = ROOT_DIR / 'code'
CACHE_ROOT = ROOT_DIR / '.cache'
LEETCODE_CACHE_DIR = CACHE_ROOT / 'leetcode'
LEETCODE_ALL_PROBLEMS_FILE = LEETCODE_CACHE_DIR / 'all.json'


def read_file(p:Path) -> str:
    with open(file=p, mode='rt', encoding='utf-8') as file:
        return file.read()


def write_file(p:Path, data:str):
    with open(file=p, mode='wt', encoding='utf-8') as file:
        file.write(data)


def patch_text(text:str, variables:dict[str, str]) -> str:
    for k, v in variables.items():
        text = text.replace(k, v)
    return text


def patch_file(src:Path, dst_dir:Path, variables:dict[str, str]):
    file_data = patch_text(read_file(src), variables)
    dst_path = dst_dir / patch_text(src.name, variables)
    dst_dir.mkdir(parents=True, exist_ok=True)
    write_file(dst_path, file_data)


def create_project(name:str, override:bool, template_dir: Path):
    project_root = CODE_DIR / name

    if not override and project_root.exists() and any(project_root.iterdir()):
        raise RuntimeError(f'{project_root} exists and not empty')

    shutil.rmtree(project_root, ignore_errors=True)

    variables = {
        "____problem_name____": name
    }
    for src_path in template_dir.rglob("*"):
        if src_path.is_file():
            dst_dir = (project_root / src_path.relative_to(template_dir)).parent.resolve()
            patch_file(src_path, dst_dir, variables)

    project_root = project_root.resolve()
    header_path = (project_root / f"{name}.hpp").resolve()

    meta = {
        "path_to_solution_header": (header_path.relative_to(project_root)).as_posix()
    }
    write_file(project_root / "metadata.json", json.dumps(meta, indent=2))

    return project_root


def format_solution_starter(starter: str, method_name: str) -> str:
    # Mask comments and literals while keeping source offsets valid.
    code = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                  lambda m: " " * len(m[0]), starter, flags=re.S)
    solution = re.search(r"\b(class|struct)\s+(Solution)\s*(?:final\s*)?(?::[^;{}]*)?\{", code)
    if not solution:
        return starter

    attributes = '[[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]'
    members = re.compile(r"[{};]|\b(?:public|private|protected)\s*:|\b"
                         + re.escape(method_name) + r"(?=\s*\()")
    depth = 1
    member_start = solution.end()
    for token in members.finditer(code, member_start):
        if token[0] == "{":
            depth += 1
        elif token[0] == "}":
            depth -= 1
            if depth == 0:
                break
        elif depth == 1 and token[0] == method_name:
            start = member_start + re.search(r"\S", code[member_start:]).start()
            indent = starter[starter.rfind("\n", 0, start) + 1:start]
            separator = "\n" + indent if not indent.strip() else " "
            starter = starter[:start] + attributes + separator + starter[start:]
            break
        if depth == 1:
            member_start = token.end()

    body = re.sub(r"^\s*public\s*:", "", starter[solution.end():], count=1)
    return ('#include "solution_name.hpp"\n\n' + starter[:solution.start()]
            + "struct" + starter[solution.end(1):solution.start(2)]
            + "LC_SOLUTION_NAME()" + starter[solution.end(2):solution.end()] + body)


def create_leetcode_project(all_problems:dict, problem_number: int, override: bool, template_dir: Path):
    """
    project_dir_name: name of folder to create (normalized)
    problem_name_raw: original problem title provided by user (used for slugging/fetch)
    """
    slug = leetcode_fetch.get_slug_by_number(problem_number, all_problems)
    assert slug

    problem_number_str = f"{problem_number:04d}"
    project_root = CODE_DIR / problem_number_str

    if override:
        shutil.rmtree(project_root, ignore_errors=True)
    else:
        if project_root.exists() and any(project_root.iterdir()):
            raise FileExistsError(f"project already exists: {project_root}")

    project_root.mkdir(parents=True, exist_ok=True)

    header_name = f"{problem_number_str}.hpp"
    header_path = (project_root / header_name).resolve()

    problem_details = leetcode_fetch.problem_details_by_slug(slug)
    assert problem_details

    test_data = ""
    try:
        sample_inputs = leetcode_fetch.get_sample_inputs(problem_details)
        sample_outputs = leetcode_fetch.get_sample_outputs(problem_details)

        def chunk_generator(lst, k):
            for i in range(0, len(lst), k):
                yield lst[i:i + k]

        inputs_per_test = len(sample_inputs) // len(sample_outputs)
        for inputs, output in zip(chunk_generator(sample_inputs, inputs_per_test), sample_outputs):
            test_data += '\n'.join(inputs)
            test_data += '\n'
            test_data += output
            test_data += '\n\n'
    except:
        pass


    starter = leetcode_fetch.get_cpp_template(problem_details)
    method_name = leetcode_fetch.get_method_name(problem_details)
    variables = {
        "____problem_name____": problem_number_str,
        "____problem_slug____": slug,
        "____solution_definition____": format_solution_starter(starter, method_name).rstrip(),
        "____method_name____": method_name,
        "____test_data____": test_data,
    }
    for src_path in template_dir.rglob("*"):
        if src_path.is_file():
            dst_dir = (project_root / src_path.relative_to(template_dir)).parent.resolve()
            patch_file(src_path, dst_dir, variables)

    meta = {"path_to_solution_header": (header_path.relative_to(project_root)).as_posix(),}
    write_file(project_root / f"{problem_number_str}.json", json.dumps(meta, indent=2))

    return project_root


def update_projects_list():
    projects_list_file = CODE_DIR / 'CMakeLists.txt'
    projects_list_file.unlink(missing_ok=True)

    with open(file=projects_list_file, mode='wt', encoding='utf-8') as f:
        f.write('cmake_minimum_required(VERSION 3.25)\n\n')
        for path in sorted(CODE_DIR.glob('*')):
            if path.is_dir() and any(path.iterdir()):
                f.write(f'add_subdirectory({path.name})\n')


# Public C++ headers, including the C compatibility headers and libstdc++'s umbrella.
STD_HEADERS = frozenset("""
    algorithm any array atomic barrier bit bitset charconv chrono codecvt compare complex
    concepts condition_variable contracts coroutine debugging deque exception execution expected filesystem
    flat_map flat_set format forward_list fstream functional future generator hazard_pointer
    hive initializer_list inplace_vector iomanip ios iosfwd iostream istream iterator latch
    limits linalg list locale map mdspan memory memory_resource meta mutex new numbers numeric
    optional ostream print queue random ranges ratio rcu regex scoped_allocator
    semaphore set shared_mutex simd source_location span spanstream sstream stack stacktrace
    stdexcept stdfloat stop_token streambuf string string_view strstream syncstream system_error
    text_encoding thread tuple type_traits typeindex typeinfo unordered_map unordered_set
    utility valarray variant vector version stdatomic.h stdnoreturn.h threads.h bits/stdc++.h
""".split()) | frozenset(
    header for name in """
        assert complex ctype errno fenv float inttypes iso646 limits locale math setjmp signal
        stdalign stdarg stdbool stddef stdint stdio stdlib string tgmath time uchar wchar wctype
    """.split() for header in ('c' + name, name + '.h')
)


def embed_includes(target_file_path: Path, *, preprocess: bool = False, no_std: bool = False) -> str:
    templates_dir = ROOT_DIR / "templates"
    if not (target_file_path.exists() and target_file_path.is_file()):
        raise FileNotFoundError()

    included: set[Path] = set()
    not_included: dict[str, str] = dict()

    src: list[tuple[str, Path]] = list()
    with open(file=target_file_path, mode="rt", encoding="utf-8") as target_file:
        for line in target_file:
            src.append((line.rstrip(), target_file_path.parent))

    result: list[tuple[str, Path]] = list()

    added_one = 1
    while added_one:
        added_one = False
        for line, source_dir in src:
            if "#pragma once" in line:
                continue

            match = re.match(r'^\s*#\s*include\s*(?:"([^"]+)"|<([^>]+)>)', line)
            if added_one or not match:
                result.append((line, source_dir))
                continue

            quoted, angled = match.groups()
            include_val = quoted or angled
            include_path = (templates_dir / include_val).resolve()
            if quoted:
                relative_path = (source_dir / include_val).resolve()
                if relative_path.is_file():
                    include_path = relative_path

            if include_path in included:
                print(f"{include_val}: skip", file=sys.stderr)
                continue
            print(f"{include_val}: embed", file=sys.stderr)

            if include_path.is_file():
                with open(file=include_path, mode="rt", encoding="utf-8") as included_file:
                    for included_line in included_file:
                        result.append((included_line.rstrip(), include_path.parent))

                included.add(include_path)
                added_one = True
            else:
                not_included[include_val] = '"' if quoted else '<'

        src = result
        result = list()

    mirror = {
        "<": ">",
        '"': '"',
    }
    lines = [f"#include {c}{val}{mirror[c]}"
             for val, c in sorted(not_included.items()) if not (no_std and val in STD_HEADERS)]
    lines.append("")
    body = "\n".join(line for line, _ in src) + ("\n" if src else "")
    if preprocess:
        body = preprocess_cpp(body)
    return ("\n".join(lines) + "\n" + body).lstrip("\n")


def leetcode_get_all_problems() -> dict:
    p = LEETCODE_ALL_PROBLEMS_FILE
    if not p.is_file():
        p.parent.mkdir(parents=True, exist_ok=True)
        data = leetcode_fetch.request_all_problems()
        p.write_text(json.dumps(data, indent=2))
    
    return json.loads(p.read_bytes())


def normalize_name(name: str) -> str:
    """
    Normalize project name: lowercase, remove non-alnum/space, collapse spaces -> underscore.
    """
    name = name.lower()
    name = re.sub(r'[^0-9a-zA-Z\s]', '', name)
    name = re.sub(r'\s+', '_', name).strip('_')
    return name


def main():
    parser = argparse.ArgumentParser()
    subparsers = parser.add_subparsers(dest='command')

    create_solution = subparsers.add_parser('create')
    create_solution.add_argument("--name", type=str, required=True)
    create_solution.add_argument("--override", type=bool, required=False, default=False)

    create_leetcode = subparsers.add_parser('create_leetcode')
    create_leetcode.add_argument("--name", type=str, required=True)
    create_leetcode.add_argument("--override", type=bool, required=False, default=False)

    create_generic = subparsers.add_parser('create_generic')
    create_generic.add_argument('--name', required=True)

    update_projects_list_parser = subparsers.add_parser('update_projects_list')

    embed_includes_parser = subparsers.add_parser('embed_includes')
    embed_includes_parser.add_argument("path", type=Path)
    embed_includes_parser.add_argument(
        "--preprocess", action="store_true",
        help="experimental: expand local macros with Clang before restoring external includes",
    )

    embed_includes_parser.add_argument(
        "--no-std", action="store_true", help="omit standard library include directives from the output",
    )

    args = parser.parse_args()
    command:str = args.command
    match command:
        case 'create':
            project_dir = create_project(args.name, args.override, template_dir=SCRIPTS_DIR / 'solution_template')
            update_projects_list()
        case 'create_generic':
            name = re.sub(r'[\s-]+', '_', args.name.strip())
            if not re.fullmatch(r'[a-zA-Z0-9_]+', name):
                create_generic.error('use letters, digits, spaces, hyphens or underscores in the name')
            project_dir = CODE_DIR / name
            try:
                project_dir.mkdir()
            except FileExistsError:
                create_generic.error(f'project already exists: {project_dir}')
            templates = SCRIPTS_DIR / 'generic_solution_template'
            for src in [SCRIPTS_DIR / 'solution_template' / 'CMakeLists.txt', *templates.iterdir()]:
                patch_file(src, project_dir, {'____problem_name____': name})
            update_projects_list()
            print(project_dir / f'{name}.hpp')
        case 'create_leetcode':
            all_problems = leetcode_get_all_problems()
            project_dir = create_leetcode_project(
                all_problems,
                int(args.name), args.override, template_dir=SCRIPTS_DIR / 'leetcode_solution_template')
            print(str(project_dir))
            update_projects_list()
        case 'update_projects_list':
            update_projects_list()
        case 'embed_includes':
            sys.stdout.write(embed_includes(args.path.resolve(), preprocess=args.preprocess, no_std=args.no_std))


if __name__ == '__main__':
    main()
