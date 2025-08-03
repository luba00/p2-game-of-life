#!/usr/bin/python3
import random

files_count = 5
field_len = 80
field_height = 25
items = [0, 1]
weights = [0.9, 0.1]

for file_num in range(files_count):
    with open(f"file{file_num}.txt", "w", newline='\n') as file:
        for row in range(field_height):
            line = ''.join(str(random.choices(items, weights=weights)[0]) 
                      for _ in range(field_len))
            file.write(line)
            if row != field_height - 1:
                file.write('\n')