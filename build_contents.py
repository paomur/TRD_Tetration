import sys
from pathlib import Path

def format_name(filename):
    # Заменяем нижнее подчеркивание на пробел, чтобы LaTeX не ругался
    filename = filename.replace('_', ' ')
    return " ".join(
        x[0].upper() + x[1:]
        for x in filename.split("-") 
        if len(x) > 0)

def remove_number(name):
    if "." in name:
        return name[name.index(".")+1:]
    return name

def main():
    include_cmds = {
        ".cpp": "\\includecpp",
        ".sh": "\\includescript",
        ".tex": "\\input",
        ".texs": "\\includetex",
        ".py": "\\includepy"
    }
    workdir_path = Path('.').absolute()
    source_path = workdir_path / 'src'

    if not source_path.exists():
        print("% Папка src не найдена!", file=sys.stderr)
        return

    subdirs = sorted([i for i in source_path.iterdir() if i.is_dir()])
    for dirpath in subdirs:
        section_name = format_name(remove_number(dirpath.name))
        print("\\section{{{}}}".format(section_name))

        files = sorted([i for i in dirpath.iterdir() if i.is_file()])
        for filepath in files:
            filename, fileext = filepath.stem, filepath.suffix.lower() # .lower() решает проблему с .CPP
            
            if fileext not in include_cmds.keys():
                # Выводим предупреждение в консоль, чтобы вы видели, что файл пропущен
                print("ВНИМАНИЕ: Файл {} пропущен (неизвестное расширение).".format(filepath.name), file=sys.stderr)
                continue
                
            subsection_name = format_name(remove_number(filename))
            file_relpath = filepath.relative_to(workdir_path).as_posix()
            
            if fileext == ".tex":
                print("{}{{{}}}".format(include_cmds[fileext], file_relpath))
            else:
                print("{}{{{}}}{{{}}}".format(include_cmds[fileext], subsection_name, file_relpath))

if __name__ == "__main__":
    main()
