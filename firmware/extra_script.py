import os
import subprocess
import sys

Import("env")

project_dir = env.subst("$PROJECT_DIR")
repo_root = os.path.abspath(os.path.join(project_dir, ".."))
embed_script = os.path.join(repo_root, "tools", "embed_web.py")

if os.path.isfile(embed_script):
    result = subprocess.run([sys.executable, embed_script], cwd=repo_root)
    if result.returncode != 0:
        raise SystemExit(result.returncode)
