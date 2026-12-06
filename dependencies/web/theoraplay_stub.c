/* Web build stand-in for theoraplay.
 * theoraplay decodes on a pthread, and threads in WebAssembly need cross-origin-isolation
 * headers that home-screen web apps on static hosting can't rely on. Until there's a
 * single-threaded decoder, every decode "fails" and the engine skips the video
 * (Video.cpp logs "Video Decoder Error!" and returns to the game). */
#include "theoraplay.h"
#include <stddef.h>

THEORAPLAY_Decoder *THEORAPLAY_startDecodeFile(const char *fname, const unsigned int maxframes, THEORAPLAY_VideoFormat vidfmt) { return NULL; }
THEORAPLAY_Decoder *THEORAPLAY_startDecode(THEORAPLAY_Io *io, const unsigned int maxframes, THEORAPLAY_VideoFormat vidfmt)
{
    if (io && io->close)
        io->close(io);
    return NULL;
}
void THEORAPLAY_stopDecode(THEORAPLAY_Decoder *decoder) {}
int THEORAPLAY_isDecoding(THEORAPLAY_Decoder *decoder) { return 0; }
int THEORAPLAY_decodingError(THEORAPLAY_Decoder *decoder) { return 1; }
int THEORAPLAY_isInitialized(THEORAPLAY_Decoder *decoder) { return 0; }
int THEORAPLAY_hasVideoStream(THEORAPLAY_Decoder *decoder) { return 0; }
int THEORAPLAY_hasAudioStream(THEORAPLAY_Decoder *decoder) { return 0; }
unsigned int THEORAPLAY_availableVideo(THEORAPLAY_Decoder *decoder) { return 0; }
unsigned int THEORAPLAY_availableAudio(THEORAPLAY_Decoder *decoder) { return 0; }
const THEORAPLAY_AudioPacket *THEORAPLAY_getAudio(THEORAPLAY_Decoder *decoder) { return NULL; }
void THEORAPLAY_freeAudio(const THEORAPLAY_AudioPacket *item) {}
const THEORAPLAY_VideoFrame *THEORAPLAY_getVideo(THEORAPLAY_Decoder *decoder) { return NULL; }
void THEORAPLAY_freeVideo(const THEORAPLAY_VideoFrame *item) {}
unsigned int THEORAPLAY_seek(THEORAPLAY_Decoder *decoder, unsigned long mspos) { return 0; }
