import csv

input_file = 'hyg_v42.csv'
output_file = 'stars.csv'

with open(input_file, 'r', encoding='utf-8') as infile, \
        open(output_file, 'w', newline='', encoding='utf-8') as outfile:
    reader = csv.reader(infile)
    writer = csv.writer(outfile)

    header = next(reader)
    writer.writerow(header)

    for row in reader:
        try:
    
            mag = float(row[13])
            if mag <= 6.0:
                writer.writerow(row)
        except (ValueError, IndexError):
            continue

print("Done! Smaller stars.csv created.")