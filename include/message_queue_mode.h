#ifndef MESSAGE_QUEUE_MODE_H
#define MESSAGE_QUEUE_MODE_H
 
#include "file_processor.h"
 
int run_message_queue_process_mode(const char *file_path, int process_count, FileStats *final_stats);
 
#endif
