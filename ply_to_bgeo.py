import os
import subprocess
import argparse
from concurrent.futures import ProcessPoolExecutor

def convert_task(paths):
    input_ply, output_bgeo = paths
    # Run the compiled binary
    result = subprocess.run(["./ply_to_bgeo", input_ply, output_bgeo], 
                            capture_output=True, text=True)
    return result.stdout.strip()

def main():
    parser = argparse.ArgumentParser(description="Multi-threaded PLY to BGEO.SC")
    parser.add_argument("input_dir", help="Folder containing .ply files")
    parser.add_argument("output_dir", help="Folder for .bgeo.sc files")
    args = parser.parse_args()

    if not os.path.exists(args.output_dir):
        os.makedirs(args.output_dir)

    # Get sorted list of PLY files
    ply_files = sorted([f for f in os.listdir(args.input_dir) if f.endswith(".ply")])
    
    tasks = []
    for f in ply_files:
        in_path = os.path.join(args.input_dir, f)
        out_path = os.path.join(args.output_dir, f.replace(".ply", ".bgeo.sc"))
        tasks.append((in_path, out_path))

    print(f"Found {len(tasks)} files. Starting conversion...")

    # Use ProcessPoolExecutor to use all CPU cores
    with ProcessPoolExecutor() as executor:
        for result in executor.map(convert_task, tasks):
            print(result)

    print("Done!")

if __name__ == "__main__":
    main()
