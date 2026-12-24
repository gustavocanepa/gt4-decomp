/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Speex 1.1.6 nb_decoder_init (see THIRD_PARTY.md). */
/* Copyright (C) 2002 Jean-Marc Valin 
   File: nb_celp.c

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:
   
   - Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
   
   - Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
   
   - Neither the name of the Xiph.org Foundation nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.
   
   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR
   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
   EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
   PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
   NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#define NULL 0
typedef short spx_word16_t;
typedef int spx_word32_t;
typedef short spx_coef_t;
typedef short spx_lsp_t;
typedef int spx_sig_t;
typedef int spx_mem_t;
typedef struct SpeexBits SpeexBits;
typedef struct SpeexSubmode SpeexSubmode;

typedef struct SpeexMode {
   const void *mode;
} SpeexMode;

#define NB_SUBMODES 16
typedef struct SpeexNBMode {
   int     frameSize;
   int     subframeSize;
   int     lpcSize;
   int     bufSize;
   int     pitchStart;
   int     pitchEnd;
   spx_word16_t gamma1;
   spx_word16_t gamma2;
   float   lag_factor;
   spx_word16_t lpc_floor;
   const SpeexSubmode *submodes[NB_SUBMODES];
   int     defaultSubmode;
   int     quality_map[11];
} SpeexNBMode;

typedef struct SpeexCallback {
   int callback_id;
   int (*func)(SpeexBits *, void *, void *);
   void *data;
   void *reserved1;
   int reserved2;
} SpeexCallback;

typedef struct CombFilterMem {
   int last_pitch;
   spx_word16_t last_pitch_gain[3];
   spx_word16_t smooth_gain;
} CombFilterMem;

#define SPEEX_MAX_CALLBACKS 16
typedef struct DecState {
   const SpeexMode *mode;
   int    first;
   int    count_lost;
   int    frameSize;
   int    subframeSize;
   int    nbSubframes;
   int    windowSize;
   int    lpcSize;
   int    bufSize;
   int    min_pitch;
   int    max_pitch;
   int    sampling_rate;
   spx_word16_t  last_ol_gain;
   char  *stack;
   spx_sig_t *inBuf;
   spx_sig_t *frame;
   spx_sig_t *excBuf;
   spx_sig_t *exc;
   spx_sig_t *innov;
   spx_lsp_t *qlsp;
   spx_lsp_t *old_qlsp;
   spx_lsp_t *interp_qlsp;
   spx_coef_t *interp_qlpc;
   spx_mem_t *mem_sp;
   spx_word32_t *pi_gain;
   int    last_pitch;
   spx_word16_t  last_pitch_gain;
   spx_word16_t  pitch_gain_buf[3];
   int    pitch_gain_buf_idx;
   int    encode_submode;
   const SpeexSubmode * const *submodes;
   int    submodeID;
   int    lpc_enh_enabled;
   CombFilterMem *comb_mem;
   SpeexCallback speex_callbacks[SPEEX_MAX_CALLBACKS];
   SpeexCallback user_callback;
   float  voc_m1;
   float  voc_m2;
   float  voc_mean;
   int    voc_offset;
   int    dtx_enabled;
} DecState;

#define ALIGN(stack,size) ((stack)+=((size)-(int)(stack))&((size)-1))
#define PUSH(stack,size,type) (ALIGN(stack,16),(stack)+=(size)*sizeof(type),(type*)((stack)-(size)*sizeof(type)))
#define PUSHS(stack,type) (ALIGN(stack,sizeof(long)),(stack)+=sizeof(type),(type*)((stack)-sizeof(type)))

void *func_00567EC0(int);
int func_00568030(SpeexBits *, void *, void *);
void func_0056E490(CombFilterMem *);
void *func_005A48D8(void *, int, unsigned);

/* nb_decoder_init: allocates a narrowband decoder state with its scratch stack, copies the
   mode parameters, carves the signal/LSP/filter buffers out of the stack and resets the
   callbacks and voice-activity statistics. */
void *func_00569FC0(const SpeexMode *m)
{
   DecState *st;
   const SpeexNBMode *mode;
   int i;

   mode=(const SpeexNBMode*)m->mode;
   st = (DecState *)func_00567EC0(sizeof(DecState)+4000*sizeof(spx_sig_t));
   st->mode=m;

   st->stack = ((char*)st) + sizeof(DecState);

   st->encode_submode = 1;

   st->first=1;
   st->frameSize = mode->frameSize;
   st->windowSize = st->frameSize*3/2;
   st->nbSubframes=mode->frameSize/mode->subframeSize;
   st->subframeSize=mode->subframeSize;
   st->lpcSize = mode->lpcSize;
   st->bufSize = mode->bufSize;
   st->min_pitch=mode->pitchStart;
   st->max_pitch=mode->pitchEnd;

   st->submodes=mode->submodes;
   st->submodeID=mode->defaultSubmode;

   st->lpc_enh_enabled=0;

   st->inBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
   st->frame = st->inBuf + st->bufSize - st->windowSize;
   st->excBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
   st->exc = st->excBuf + st->bufSize - st->windowSize;
   func_005A48D8(st->inBuf, 0, st->bufSize*sizeof(spx_sig_t));
   func_005A48D8(st->excBuf, 0, st->bufSize*sizeof(spx_sig_t));
   st->innov = PUSH(st->stack, st->frameSize, spx_sig_t);

   st->interp_qlpc = PUSH(st->stack, st->lpcSize+1, spx_coef_t);
   st->qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
   st->old_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
   st->interp_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
   st->mem_sp = PUSH(st->stack, 5*st->lpcSize, spx_mem_t);
   st->comb_mem = PUSHS(st->stack, CombFilterMem);
   func_0056E490(st->comb_mem);

   st->pi_gain = PUSH(st->stack, st->nbSubframes, spx_word32_t);
   st->last_pitch = 40;
   st->count_lost=0;
   st->pitch_gain_buf[0] = st->pitch_gain_buf[1] = st->pitch_gain_buf[2] = 0;
   st->pitch_gain_buf_idx = 0;

   st->sampling_rate=8000;
   st->last_ol_gain = 0;

   st->user_callback.func = &func_00568030;
   st->user_callback.data = NULL;
   for (i=0;i<16;i++)
      st->speex_callbacks[i].func = NULL;

   st->voc_m1=st->voc_m2=st->voc_mean=0;
   st->voc_offset=0;
   st->dtx_enabled=0;
   return st;
}
