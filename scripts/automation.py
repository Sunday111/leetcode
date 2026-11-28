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
    # Leave leading includes and starter comments outside the solution's target scope.
    preamble = re.match(r"(?:\s+|//[^\n]*|/\*.*?\*/|#\s*include\b[^\n]*)*", starter, re.S)[0]
    definition, renamed = re.subn(
        r"\bclass\s+Solution\b", "class LC_SOLUTION_NAME()", starter[len(preamble):], count=1,
    )
    if renamed:
        preamble = '#include "solution_name.hpp"\n' + preamble

    variables = {
        "____problem_name____": problem_number_str,
        "____solution_preamble____": f"// https://leetcode.com/problems/{slug}/\n\n{preamble}".rstrip(),
        "____solution_definition____": definition.rstrip(),
        "____method_name____": leetcode_fetch.get_method_name(problem_details),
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


def embed_includes(target_file_path: Path, *, preprocess: bool = False) -> str:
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
        include = "#include "
        for line, source_dir in src:
            if "#pragma once" in line:
                continue

            idx = line.find(include)

            if idx == -1 or added_one:
                result.append((line, source_dir))
                continue

            part = line[idx + len(include) :].strip()

            idx = part.find('//')
            if idx != -1:
                part = part[:idx].strip()

            assert len(part) > 2
            assert part[0] in '"<'
            assert part[-1] in '">'
            include_val = part[1:-1]
            include_path = (templates_dir / include_val).resolve()
            if part[0] == '"':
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
                not_included[include_val] = part[0]

        src = result
        result = list()

    mirror = {
        "<": ">",
        '"': '"',
    }
    lines = [f"#include {c}{val}{mirror[c]}"
             for val, c in sorted(not_included.items())]
    lines.append("")
    body = "\n".join(line for line, _ in src) + ("\n" if src else "")
    if preprocess:
        body = preprocess_cpp(body)
    return "\n".join(lines) + "\n" + body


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

    update_projects_list_parser = subparsers.add_parser('update_projects_list')

    embed_includes_parser = subparsers.add_parser('embed_includes')
    embed_includes_parser.add_argument("path", type=Path)
    embed_includes_parser.add_argument(
        "--preprocess", action="store_true",
        help="experimental: expand local macros with Clang before restoring external includes",
    )

    args = parser.parse_args()
    command:str = args.command
    match command:
        case 'create':
            project_dir = create_project(args.name, args.override, template_dir=SCRIPTS_DIR / 'solution_template')
            update_projects_list()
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
            sys.stdout.write(embed_includes(args.path.resolve(), preprocess=args.preprocess))


if __name__ == '__main__':
    main()
