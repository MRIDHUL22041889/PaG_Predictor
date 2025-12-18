#include "my_pred.h"
#include <cassert>
#include <sstream>

// global variable
MyPred my_pred;

void MyPred::init() { for (int i = 0; i < PBHT_SIZE; i++) pbht[i] = 0;
for (int i=0;i<GPHT_SIZE;i++) gpht[i]=01;}

void MyPred::fini() {}

bool MyPred::predict(uint64_t seq_no, uint8_t piece, uint64_t pc)
{
    uint32_t bht_index = (pc >> 2) & (PBHT_SIZE - 1);
    uint16_t local_hist = pbht[bht_index];
    uint8_t counter = gpht[local_hist];
    return (counter >= 2);
}

void MyPred::spec_update(uint64_t seq_no, uint8_t piece, uint64_t pc, const bool resolve_dir, const bool pred_dir, const uint64_t next_pc)
{
    //---------------------------------------------------------------------------------------//
    // Remember that the spec_update function is called right after the BP predicted for
    // the branch. In a real processor, you WON'T know the real outcome of the branch
    // (i.e., `resolve_dir` and `next_pc` arguments), at this point. It will only be
    //Search forward: Type / followed by the search pattern, then press Enter.
    // known AFTER the branch is executed (when the `update` function is called).
    // Then why do we provide you the `resolve_dir` and `next_pc` arguments here?
    // This is to update any path history structures that you may use to make
    // subsequent predictions, without taking complex branch recovery code into account.
    // For example, here we use the `resolve_dir` argument to update the GHR, which
    // will be used to make subsequent branch predictions.
    // But observe that: we *WILL NOT* use any of this information to update the PHT
    // at this stage. That will only happen at the `update` function call.
    //
    // If you are unsure whether your usage of `resolve_dir` and `next_pc`
    // in this spec_update function is valid or not, please email us.
    //---------------------------------------------------------------------------------------//

  //  local_hist = ((local_hist << 1) | (pred_dir ? 1 : 0)) & ((1 << PBHT_REG_LEN) - 1);
   // pbht[bht_index] = local_hist;

}

void MyPred::update(uint64_t seq_no, uint8_t piece, uint64_t pc, const bool resolve_dir, const bool pred_dir, const uint64_t next_pc)
{	uint32_t bht_index = (pc >> 2) & (PBHT_SIZE - 1);
	uint16_t local_hist = pbht[bht_index];
	pbht[bht_index] = ((pbht[bht_index] << 1) | (resolve_dir ? 1 : 0)) & ((1 << PBHT_REG_LEN) - 1);

	uint8_t &counter = gpht[local_hist];
	if (resolve_dir) {
    	if (counter < 3)
        	counter++;
	} else {
    	if (counter > 0)
        	counter--;
	}

	

}

void MyPred::commit(uint64_t seq_no, uint8_t piece, uint64_t pc)
{
   // std::string br_id = get_br_id(seq_no, piece, pc);
   // br_hist.erase(br_id);
}
