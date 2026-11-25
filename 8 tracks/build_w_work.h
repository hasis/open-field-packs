// 8 tracks 14 (hasis, a prototype for open-field issue 15): the buffers this pack uses only after the start live in
// level-6 working memory (the card's third ask, "work", 107,840 bytes), out of the packs' shared room: the lift / drop
// stages (2 x 32 KiB, build_b_edit.cpp), tracks 5-8's play windows and loop buffers (19,200 + 19,008 bytes,
// build_b_play.cpp and build_b_xfade.cpp) and the clip-edge fade stage (4 KiB, build_b_xfade.cpp). The maps, filled at
// the tape's load, stay in the pack. The base hands the memory over a few frames after the start, cleared to 0, and
// never takes it back; op1f_memory answers 0 until then, from any thread (the audio thread may call it). Until then:
// tracks 5-8 play nothing (as with the cache's four-track fallback), no loop crossfade is computed, an edit is refused.
// Each unit keeps its own copy of the block's address (one load once it is there).
#ifndef BUILD_W_WORK_H
#define BUILD_W_WORK_H
enum {
    WORK_ASK = 2,                       // places, keeps, memory: recipe.json's order
    WORK_STAGE_A = 0,                   // every offset a multiple of 32 (the ask's alignment)
    WORK_STAGE_B = 32768,
    WORK_WINDOW = 65536,
    WORK_LOOP = 84736,
    WORK_XSTAGE = 103744,
    WORK_BYTES = 107840
};
extern "C" const unsigned char op1f_card_8_tracks[] asm("op1f_card_8_tracks");
extern "C" void* op1f_memory(const void* card, unsigned ask) asm("op1f_memory");
static unsigned char* work_base;
static inline unsigned char* ext_work() {
    if (!work_base) work_base = (unsigned char*)op1f_memory(op1f_card_8_tracks, WORK_ASK);
    return work_base;
}
#endif
