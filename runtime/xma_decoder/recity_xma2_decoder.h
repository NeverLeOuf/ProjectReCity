#ifndef RECITY_XMA2_DECODER_H
#define RECITY_XMA2_DECODER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RECITY_XMA2_PACKET_BYTES 2048u

typedef struct ReCityXma2Decoder ReCityXma2Decoder;
typedef struct ReCityXma2PcmBlock ReCityXma2PcmBlock;

enum ReCityXma2Status {
  RECITY_XMA2_OK = 0,
  RECITY_XMA2_INVALID_ARGUMENT = 1,
  RECITY_XMA2_INVALID_FORMAT = 2,
  RECITY_XMA2_BAD_PACKET_SIZE = 3,
  RECITY_XMA2_OUT_OF_MEMORY = 4,
  RECITY_XMA2_DECODER_FAILURE = 5,
  RECITY_XMA2_PANIC = 6,
};

int32_t recity_xma2_decoder_create(uint32_t sample_rate, uint32_t channels,
                                    ReCityXma2Decoder **out_decoder);
int32_t recity_xma2_decode_buffer(ReCityXma2Decoder *decoder,
                                   const uint8_t *input, size_t input_len,
                                   ReCityXma2PcmBlock **out_block);
void recity_xma2_decoder_destroy(ReCityXma2Decoder *decoder);
const int16_t *recity_xma2_pcm_data(const ReCityXma2PcmBlock *block);
size_t recity_xma2_pcm_sample_count(const ReCityXma2PcmBlock *block);
void recity_xma2_pcm_destroy(ReCityXma2PcmBlock *block);

#ifdef __cplusplus
}
#endif

#endif
