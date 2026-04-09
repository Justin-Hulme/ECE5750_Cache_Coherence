from pathlib import Path
import subprocess

folder = Path("cache_dumps")

for file in folder.iterdir():
    if file.is_file():
        result = subprocess.run(
            ["./main", "0", "0", "0", str(file)],
            capture_output=True,
            text=True
        )

        print(f"===== {file.name} =====")
        print(result.stdout)

        if result.stderr:
            print("ERROR:", result.stderr)