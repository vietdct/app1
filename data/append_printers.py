import uuid
import random
import re

file_path = r"c:\assignments\x64\Debug\data\printer_list.csv"
brands = ["HP","CANON","EPSON","OTHER"]

def find_start_index(lines):
    max_idx = -1
    for line in lines[1:]:
        m = re.search(r'Model\s*(\d+)', line)
        if m:
            try:
                idx = int(m.group(1))
                if idx > max_idx:
                    max_idx = idx
            except:
                pass
    return max_idx + 1 if max_idx >= 0 else 0

if __name__ == '__main__':
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            lines = f.read().splitlines()
    except FileNotFoundError:
        print('ERROR: CSV file not found:', file_path)
        raise

    start = find_start_index(lines)
    date_bought = "2026-05-27 14:45:25"
    count = 1000

    with open(file_path, 'a', encoding='utf-8', newline='') as f:
        for i in range(count):
            model_idx = start + i
            guid = '{' + str(uuid.uuid4()).upper() + '}'
            brand = random.choice(brands)
            warranty = random.randint(4, 48)
            line = f"{guid},Model {model_idx},{brand},{date_bought},{warranty},ACTIVE\n"
            f.write(line)

    # print summary and last 5 lines
    with open(file_path, 'r', encoding='utf-8') as f:
        all_lines = f.read().splitlines()
    total = len(all_lines) - 1  # exclude header
    print(f'Appended {count} rows. Total data rows now: {total}')
    print('Last 5 lines:')
    for L in all_lines[-5:]:
        print(L)
