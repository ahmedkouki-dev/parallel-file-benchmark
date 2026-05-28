#!/bin/bash
 
OUTPUT_FILE="data/large_test.txt"
LINES=${1:-100000}
 
mkdir -p data
 
echo "Generating $LINES lines into $OUTPUT_FILE ..."
 
rm -f "$OUTPUT_FILE"
 
for i in $(seq 1 "$LINES"); do
    echo "This is line number $i for operating systems benchmarking with processes threads pipes shared memory semaphores" >> "$OUTPUT_FILE"
done
 
echo "Done."
echo "File: $OUTPUT_FILE"
wc -l -w -m "$OUTPUT_FILE"
