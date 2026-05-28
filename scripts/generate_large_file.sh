#!/bin/bash
 
OUTPUT_FILE="data/large_test.txt"
NUM_LINES="${1:-100000}"
 
mkdir -p data
 
echo "Generating $NUM_LINES lines into $OUTPUT_FILE ..."
 
rm -f "$OUTPUT_FILE"
 
i=1
while [ "$i" -le "$NUM_LINES" ]; do
    echo "This is line number $i for operating systems benchmarking with processes threads pipes shared memory semaphores" >> "$OUTPUT_FILE"
    i=$((i + 1))
done
 
echo "Done."
echo "File: $OUTPUT_FILE"
wc -l -w -m "$OUTPUT_FILE"
