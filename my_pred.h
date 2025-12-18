#ifndef __MY_PRED_H__
#define __MY_PRED_H__

#include <cstdint>
#include <string>
#include <unordered_map>

#define PBHT_REG_LEN 10
#define PBHT_SIZE 1024
#define GPHT_SIZE 1024

//--------------------------------------------------------//
// This implements a two-level global branch predictor
// as we covered in the lecture.
//--------------------------------------------------------//
class MyPred
{
private:
    uint16_t pbht[PBHT_SIZE];
    uint8_t gpht[GPHT_SIZE];

    // this metadata is only to keep track of ghr values
    // to properly update the BP structures at execute stage.
    // Technically, this information could have been stored
    // along with the instruction itself. But since we don't
    // have access to such APIs, we are storing it by ourselves.
   

public:
    MyPred() {}
    ~MyPred() {}

    // interface functions
    void init();
    void fini();
    bool predict(uint64_t seq_no, uint8_t piece, uint64_t pc);
    void spec_update(uint64_t seq_no, uint8_t piece, uint64_t pc, const bool resolve_dir, const bool pred_dir, const uint64_t next_pc);
    void update(uint64_t seq_no, uint8_t piece, uint64_t pc, const bool resolve_dir, const bool pred_dir, const uint64_t next_pc);
    void commit(uint64_t seq_no, uint8_t piece, uint64_t pc);
};

#endif

// global variable
extern MyPred my_pred;
