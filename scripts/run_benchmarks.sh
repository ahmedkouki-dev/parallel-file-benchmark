#!/bin/bash
 
FILE=${1:-data/large_test.txt}
PROCESSES=${2:-4}
THREADS=${3:-4}
 
mkdir -p results
 
RESULT_FILE="results/benchmark_results.txt"
 
echo "Parallel File Benchmark Results" > "$RESULT_FILE"
echo "File: $FILE" >> "$RESULT_FILE"
echo "Processes: $PROCESSES" >> "$RESULT_FILE"
echo "Threads: $THREADS" >> "$RESULT_FILE"
echo "Date: $(date)" >> "$RESULT_FILE"
echo "========================================" >> "$RESULT_FILE"
echo "" >> "$RESULT_FILE"
 
run_mode() {
    MODE=$1
    echo "Running mode: $MODE"
    echo "----- MODE: $MODE -----" >> "$RESULT_FILE"
 
    ./parallel_benchmark -f "$FILE" -m "$MODE" -p "$PROCESSES" -t "$THREADS" >> "$RESULT_FILE" 2>&1
 
    echo "" >> "$RESULT_FILE"
    echo "========================================" >> "$RESULT_FILE"
    echo "" >> "$RESULT_FILE"
}
 
make clean
make
 
run_mode sequential
run_mode process
run_mode shm
run_mode mq
run_mode thread
run_mode hybrid
run_mode exec
 
echo "Benchmark finished."
echo "Results saved in: $RESULT_FILE"
