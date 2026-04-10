from pathlib import Path
import subprocess
import csv

folder = Path("cache_dumps")

with open("output.csv", "w", newline="") as csvfile:
    writer = csv.writer(csvfile)
    
    # header
    writer.writerow(["File", "Binary", "Trace", "Cache Size", "Associativity", "Way", "Cache 1", "Cache 2", "Address", "Violation Type", "Status"])

    for file in folder.iterdir():
        if not file.is_file():
            continue

        file_name_parts = file.name.strip().split("_")

        binary = file_name_parts[0]
        trace = file_name_parts[1]
        cache_size = file_name_parts[2]
        associativity = file_name_parts[3]
        way = file_name_parts[4]

        result = subprocess.run(
            ["./main_debug", "0", "0", "0", str(file)],
            capture_output=True,
            text=True
        )

        lines = result.stdout.strip().splitlines()
        # print(lines)

        if not lines:
            continue

        # Case 1: coherent
        if "protocol appears coherent" in lines[0]:
            writer.writerow([file.name, binary, trace, cache_size, associativity, way, "", "", "", "", "coherent"])
            continue

        # Case 2: violations
        for line in lines:
            parts = [p.strip() for p in line.split(",")]

            if len(parts) != 4:
                print("!")
                continue  # skip malformed lines

            cache, set_num, addr, state = parts

            writer.writerow([
                file.name,
                binary, 
                trace, 
                cache_size, 
                associativity, 
                way, 
                cache,
                set_num,
                addr,
                state,
                "violation"
            ])