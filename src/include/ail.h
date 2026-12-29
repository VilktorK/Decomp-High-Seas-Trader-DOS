#ifndef HST_AIL_H
#define HST_AIL_H

/*
 * The public interface of the Miles Sound System, AIL version 3.01, as High Seas Trader calls it.
 *
 * The names are the ones the library prints in its own log ("AIL_startup()", "AIL_set_sample_volume(0x%X,%d)"),
 * and the types follow the log formats and the code that calls them. Every AIL_ function is __cdecl: its arguments
 * are on the stack and the caller removes them. The library's own records are defined in src/miles/miles.h, which
 * includes this file.
 *
 * Handles are pointers to the library's records. Only the sample's fields are public: the game reads one of them.
 */

/* Records of the library. */
typedef struct Driver Driver;           /* an installed driver: descriptor, image and real-mode memory */
typedef struct DigDriver DigDriver;     /* a digital (DIG) output driver */
typedef struct MdiDriver MdiDriver;     /* a MIDI (MDI) driver */
typedef struct Sample Sample;           /* a sample handle */
typedef struct Sequence Sequence;       /* a sequence handle (one XMIDI sequence) */
typedef struct WaveSynth WaveSynth;     /* a wave synthesizer */

/* The register block of AIL_call_driver: the words of the real-mode registers AX, BX, CX, DX, SI and DI. */
typedef struct DriverRegs {
    unsigned short ax;
    unsigned short bx;
    unsigned short cx;
    unsigned short dx;
    unsigned short si;
    unsigned short di;
} DriverRegs;

/* The user value of a timer: the argument of its callback, and the value AIL_set_timer_user stores and gives back. The DOS
 * build's pointers are 32 bits, so it is an unsigned int there; the portable build keeps a host pointer, which is uintptr_t. */
#ifdef __WATCOMC__
typedef unsigned int TimerUser;
#else
#include <stdint.h>
typedef uintptr_t TimerUser;
#endif

/* Callbacks. The library calls them with the arguments on the stack. */
typedef void (__cdecl *TimerCallback)(TimerUser user);
typedef void (__cdecl *SampleCallback)(Sample *sample);

/* A sample record, 0x894 bytes. The stream buffers are two entries of each array, indexed by currentBuffer. */
struct Sample {
    DigDriver *dig;                 /* +0x00 the DIG driver that owns the sample */
    int state;                      /* +0x04 AIL_SAMPLE_FREE, _DONE, _PLAYING or _STOPPED */
    char *bufferAddress[2];         /* +0x08 start of each stream buffer */
    int bufferLength[2];            /* +0x10 length of each stream buffer; 0 means no data */
    int bufferPosition[2];          /* +0x18 position in each stream buffer */
    int bufferEmpty[2];             /* +0x20 1 when the buffer has no data */
    int currentBuffer;              /* +0x28 index of the buffer that plays */
    int readyState;                 /* +0x2C kept between calls by MssGetReadyBuffer; -2 resets it */
    int loopCount;                  /* +0x30 */
    int format;                     /* +0x34 */
    unsigned int flags;             /* +0x38 */
    int playbackRate;               /* +0x3C */
    int volume;                     /* +0x40 0 to 127 */
    int pan;                        /* +0x44 0 (left) to 127 (right) */
    int leftGain[256];              /* +0x48 gain ramp of the left channel, built by MssUpdateSampleGains */
    int rightGain[256];             /* +0x448 gain ramp of the right channel */
    SampleCallback sobCallback;     /* +0x848 start of buffer */
    SampleCallback eobCallback;     /* +0x84C end of buffer */
    SampleCallback eosCallback;     /* +0x850 end of sample */
    int userData[8];                /* +0x854 the eight user values of AIL_set_sample_user_data */
    SampleCallback eofCallback;     /* +0x874 end of file (Creative Voice and WAVE samples) */
    char *vocBlock;                 /* +0x878 the next Creative Voice block to run */
    char *vocLoopBlock;             /* +0x87C the block that Creative Voice loop command 6 started at */
    int vocLoopCount;               /* +0x880 the loop count of that loop (command 7 counts it down) */
    int vocStartMarker;             /* +0x884 the marker that AIL_set_sample_file looks for */
    int vocMarkerHit;               /* +0x888 1 when the marker was found, 0 otherwise */
    int finishUnk;                  /* +0x88C positive: release the handle when the sample finishes; then -1 */
    int savedState;                 /* +0x890 copy of state, made by MssConfigureDigDriver and put back by it later */
};
typedef void (__cdecl *SequenceCallback)(Sequence *sequence);
typedef int (__cdecl *SequenceEventCallback)(Sequence *sequence, int valueUnk, int extraUnk);
typedef int (__cdecl *ChannelEventCallback)(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2);
typedef int (__cdecl *TimbreCallback)(MdiDriver *driver, int bank, int patch);

/* Sample states, as AIL_sample_status returns them (the values are the library's). */
#define AIL_SAMPLE_FREE 1
#define AIL_SAMPLE_DONE 2
#define AIL_SAMPLE_PLAYING 4
#define AIL_SAMPLE_STOPPED 8

/* Sequence states, as AIL_sequence_status returns them. */
#define AIL_SEQUENCE_FREE 1
#define AIL_SEQUENCE_DONE 2
#define AIL_SEQUENCE_PLAYING 4
#define AIL_SEQUENCE_STOPPED 8

/* Startup, shutdown and the log. */
/* GLOBAL: HST 0x0006CA7C */
extern void __cdecl AIL_startup(void);
/* GLOBAL: HST 0x0006CBF8 */
extern void __cdecl AIL_shutdown(void);
/* GLOBAL: HST 0x0006CC8B */
extern int __cdecl AIL_set_preference(int number, int value);

/* Real-mode interrupt vectors and the 16-bit interrupt routines. */
/* GLOBAL: HST 0x0006CD8F */
extern unsigned int __cdecl AIL_get_real_vect(unsigned int vect);
/* GLOBAL: HST 0x0006CE7A */
extern void __cdecl AIL_set_real_vect(unsigned int vect, unsigned int handler);
/* GLOBAL: HST 0x0006CEF3 */
extern void __cdecl AIL_set_USE16_ISR(int irq, unsigned int isr, unsigned int dataSegment);
/* GLOBAL: HST 0x0006CF7D */
extern void __cdecl AIL_restore_USE16_ISR(int irq);

/* Drivers: the real-mode driver call and the delay in retraces. */
/* GLOBAL: HST 0x0006D004 */
extern int __cdecl AIL_call_driver(Driver *driver, int function, DriverRegs *inRegs, DriverRegs *outRegs);
/* GLOBAL: HST 0x0006D11A */
extern void __cdecl AIL_delay(int retraces);

/* Timers. A timer handle is 4 times its slot, and 0xFFFFFFFF means none. */
/* GLOBAL: HST 0x0006D18C */
extern unsigned int __cdecl AIL_register_timer(TimerCallback callback);
/* GLOBAL: HST 0x0006D277 */
extern TimerUser __cdecl AIL_set_timer_user(unsigned int timer, TimerUser user);
/* GLOBAL: HST 0x0006D36A */
extern void __cdecl AIL_set_timer_period(unsigned int timer, unsigned int microseconds);
/* GLOBAL: HST 0x0006D3E0 */
extern void __cdecl AIL_set_timer_frequency(unsigned int timer, unsigned int hertz);
/* GLOBAL: HST 0x0006D456 */
extern void __cdecl AIL_set_timer_divisor(unsigned int timer, unsigned int divisor);
/* GLOBAL: HST 0x0006D4CC */
extern unsigned int __cdecl AIL_interrupt_divisor(void);
/* GLOBAL: HST 0x0006D5AA */
extern void __cdecl AIL_start_timer(unsigned int timer);
/* GLOBAL: HST 0x0006D617 */
extern void __cdecl AIL_start_all_timers(void);
/* GLOBAL: HST 0x0006D679 */
extern void __cdecl AIL_stop_timer(unsigned int timer);
/* GLOBAL: HST 0x0006D6E6 */
extern void __cdecl AIL_stop_all_timers(void);
/* GLOBAL: HST 0x0006D748 */
extern void __cdecl AIL_release_timer_handle(unsigned int timer);
/* GLOBAL: HST 0x0006D7B5 */
extern void __cdecl AIL_release_all_timers(void);

/* Installing drivers. An io block is six ints of driver settings (the environment that the driver reads). */
/* GLOBAL: HST 0x0006D817 */
extern int *__cdecl AIL_get_IO_environment(Driver *driver);
/* GLOBAL: HST 0x0006D8FC */
extern Driver *__cdecl AIL_install_driver(void *driverImage, unsigned int driverSize);
/* GLOBAL: HST 0x0006D9EF */
extern void __cdecl AIL_uninstall_driver(Driver *driver);

/* Digital output (DIG) drivers and their samples. */
/* GLOBAL: HST 0x0006DA5C */
extern DigDriver *__cdecl AIL_install_DIG_driver_file(char *filename, void *io);
/* GLOBAL: HST 0x0006DB49 */
extern void __cdecl AIL_uninstall_DIG_driver(DigDriver *dig);
/* GLOBAL: HST 0x0006E88F */
extern DigDriver *__cdecl AIL_install_DIG_driver_image(void *driverImage, unsigned int driverSize, int *io);
/* GLOBAL: HST 0x0006F273 */
extern int __cdecl AIL_active_sample_count(DigDriver *dig);

/* GLOBAL: HST 0x0006DBB6 */
extern Sample *__cdecl AIL_allocate_sample_handle(DigDriver *dig);
/* GLOBAL: HST 0x0006DC9B */
extern Sample *__cdecl AIL_allocate_file_sample(DigDriver *dig, void *fileImage, int block);
/* GLOBAL: HST 0x0006DD9A */
extern void __cdecl AIL_release_sample_handle(Sample *sample);
/* GLOBAL: HST 0x0006DE07 */
extern void __cdecl AIL_init_sample(Sample *sample);
/* GLOBAL: HST 0x0006DE74 */
extern int __cdecl AIL_set_sample_file(Sample *sample, void *fileImage, int block);
/* GLOBAL: HST 0x0006DF7A */
extern void __cdecl AIL_set_sample_address(Sample *sample, void *start, unsigned int length);
/* GLOBAL: HST 0x0006DFFC */
extern void __cdecl AIL_set_sample_type(Sample *sample, int format, unsigned int flags);
/* GLOBAL: HST 0x0006E07E */
extern void __cdecl AIL_start_sample(Sample *sample);
/* GLOBAL: HST 0x0006E0EB */
extern void __cdecl AIL_stop_sample(Sample *sample);
/* GLOBAL: HST 0x0006E158 */
extern void __cdecl AIL_resume_sample(Sample *sample);
/* GLOBAL: HST 0x0006E1C5 */
extern void __cdecl AIL_end_sample(Sample *sample);
/* GLOBAL: HST 0x0006E232 */
extern void __cdecl AIL_set_sample_playback_rate(Sample *sample, int playbackRate);
/* GLOBAL: HST 0x0006E2A8 */
extern void __cdecl AIL_set_sample_volume(Sample *sample, int volume);
/* GLOBAL: HST 0x0006E31E */
extern void __cdecl AIL_set_sample_pan(Sample *sample, int pan);
/* GLOBAL: HST 0x0006E394 */
extern void __cdecl AIL_set_sample_loop_count(Sample *sample, int loopCount);
/* GLOBAL: HST 0x0006E40A */
extern unsigned int __cdecl AIL_sample_status(Sample *sample);
/* GLOBAL: HST 0x0006E4EF */
extern int __cdecl AIL_sample_playback_rate(Sample *sample);
/* GLOBAL: HST 0x0006E5E0 */
extern int __cdecl AIL_sample_volume(Sample *sample);
/* GLOBAL: HST 0x0006E6C5 */
extern int __cdecl AIL_sample_pan(Sample *sample);
/* GLOBAL: HST 0x0006E7AA */
extern int __cdecl AIL_sample_loop_count(Sample *sample);
/* GLOBAL: HST 0x0006E988 */
extern int __cdecl AIL_minimum_sample_buffer_size(Sample *sample, int scaleUnk, int format);
/* GLOBAL: HST 0x0006EA81 */
extern int __cdecl AIL_sample_buffer_ready(Sample *sample);
/* GLOBAL: HST 0x0006EB66 */
extern void __cdecl AIL_load_sample_buffer(Sample *sample, unsigned int bufferNum, void *buffer, unsigned int length);
/* GLOBAL: HST 0x0006EBF5 */
extern void __cdecl AIL_set_sample_position(Sample *sample, unsigned int position);
/* GLOBAL: HST 0x0006EC6B */
extern unsigned int __cdecl AIL_sample_position(Sample *sample);

/* The callbacks of a sample return the callback they replace. */
/* GLOBAL: HST 0x0006ED50 */
extern SampleCallback __cdecl AIL_register_SOB_callback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x0006EE3D */
extern SampleCallback __cdecl AIL_register_EOB_callback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x0006EF2A */
extern SampleCallback __cdecl AIL_register_EOS_callback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x0006F017 */
extern SampleCallback __cdecl AIL_register_EOF_callback(Sample *sample, SampleCallback callback);
/* GLOBAL: HST 0x0006F104 */
extern void __cdecl AIL_set_sample_user_data(Sample *sample, unsigned int index, int value);
/* GLOBAL: HST 0x0006F186 */
extern int __cdecl AIL_sample_user_data(Sample *sample, unsigned int index);

/* MIDI (MDI) drivers and their sequences. */
/* GLOBAL: HST 0x0006F358 */
extern MdiDriver *__cdecl AIL_install_MDI_driver_file(char *filename, void *io);
/* GLOBAL: HST 0x0006F445 */
extern void __cdecl AIL_uninstall_MDI_driver(MdiDriver *driver);
/* GLOBAL: HST 0x0006FDBF */
extern MdiDriver *__cdecl AIL_install_MDI_driver_image(void *driverImage, unsigned int driverSize, int *io);
/* GLOBAL: HST 0x0006FEB8 */
extern void __cdecl AIL_set_GTL_filename_prefix(char *prefix);
/* GLOBAL: HST 0x0007021B */
extern int __cdecl AIL_active_sequence_count(MdiDriver *driver);

/* GLOBAL: HST 0x0006F4B2 */
extern Sequence *__cdecl AIL_allocate_sequence_handle(MdiDriver *driver);
/* GLOBAL: HST 0x0006F597 */
extern void __cdecl AIL_release_sequence_handle(Sequence *sequence);
/* GLOBAL: HST 0x0006F604 */
extern int __cdecl AIL_init_sequence(Sequence *sequence, void *start, int sequenceNum);
/* GLOBAL: HST 0x0006F6FD */
extern void __cdecl AIL_start_sequence(Sequence *sequence);
/* GLOBAL: HST 0x0006F76A */
extern void __cdecl AIL_stop_sequence(Sequence *sequence);
/* GLOBAL: HST 0x0006F7D7 */
extern void __cdecl AIL_resume_sequence(Sequence *sequence);
/* GLOBAL: HST 0x0006F844 */
extern void __cdecl AIL_end_sequence(Sequence *sequence);
/* GLOBAL: HST 0x0006F8B1 */
extern void __cdecl AIL_set_sequence_tempo(Sequence *sequence, int tempo, int milliseconds);
/* GLOBAL: HST 0x0006F933 */
extern void __cdecl AIL_set_sequence_volume(Sequence *sequence, int volume, int milliseconds);
/* GLOBAL: HST 0x0006F9B5 */
extern void __cdecl AIL_set_sequence_loop_count(Sequence *sequence, int loopCount);
/* GLOBAL: HST 0x0006FA2B */
extern unsigned int __cdecl AIL_sequence_status(Sequence *sequence);
/* GLOBAL: HST 0x0006FB10 */
extern int __cdecl AIL_sequence_tempo(Sequence *sequence);
/* GLOBAL: HST 0x0006FBF5 */
extern int __cdecl AIL_sequence_volume(Sequence *sequence);
/* GLOBAL: HST 0x0006FCDA */
extern int __cdecl AIL_sequence_loop_count(Sequence *sequence);

/* Timbres (the instrument patches of a sequence) and the timbre callback. */
/* GLOBAL: HST 0x0006FF25 */
extern int __cdecl AIL_timbre_status(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x0007001E */
extern int __cdecl AIL_install_timbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00070117 */
extern void __cdecl AIL_protect_timbre(MdiDriver *driver, int bank, int patch);
/* GLOBAL: HST 0x00070199 */
extern void __cdecl AIL_unprotect_timbre(MdiDriver *driver, int bank, int patch);

/* Sequence playback: controllers, positions, branches and the sequence callbacks. */
/* GLOBAL: HST 0x00070300 */
extern int __cdecl AIL_controller_value(Sequence *sequence, int channel, int controller);
/* GLOBAL: HST 0x000703F9 */
extern int __cdecl AIL_channel_notes(Sequence *sequence, int channel);
/* GLOBAL: HST 0x000704E6 */
extern void __cdecl AIL_sequence_position(Sequence *sequence, int *beat, int *measure);
/* GLOBAL: HST 0x000705EE */
extern void __cdecl AIL_branch_index(Sequence *sequence, unsigned int index);
/* GLOBAL: HST 0x00070664 */
extern SequenceEventCallback __cdecl AIL_register_prefix_callback(Sequence *sequence, SequenceEventCallback callback);
/* GLOBAL: HST 0x00070751 */
extern SequenceEventCallback __cdecl AIL_register_trigger_callback(Sequence *sequence, SequenceEventCallback callback);
/* GLOBAL: HST 0x0007083E */
extern SequenceCallback __cdecl AIL_register_sequence_callback(Sequence *sequence, SequenceCallback callback);
/* GLOBAL: HST 0x0007092B */
extern ChannelEventCallback __cdecl AIL_register_event_callback(MdiDriver *driver, ChannelEventCallback callback);
/* GLOBAL: HST 0x00070A18 */
extern TimbreCallback __cdecl AIL_register_timbre_callback(MdiDriver *driver, TimbreCallback callback);
/* GLOBAL: HST 0x00070B05 */
extern void __cdecl AIL_set_sequence_user_data(Sequence *sequence, unsigned int index, int value);
/* GLOBAL: HST 0x00070B87 */
extern int __cdecl AIL_sequence_user_data(Sequence *sequence, unsigned int index);
/* GLOBAL: HST 0x00070C74 */
extern void __cdecl AIL_register_ICA_array(Sequence *sequence, void *icaArray);

/* MIDI channels: a driver channel is locked for a sequence, and a sequence channel maps to it. AIL_lock_channel
 * returns the driver channel number (its index plus one, 2 to 9), or 0 when none is free. */
/* GLOBAL: HST 0x00070CEA */
extern int __cdecl AIL_lock_channel(MdiDriver *driver);
/* GLOBAL: HST 0x00070DE7 */
extern void __cdecl AIL_release_channel(MdiDriver *driver, int channel);
/* GLOBAL: HST 0x00070E63 */
extern void __cdecl AIL_map_sequence_channel(Sequence *sequence, int sequenceChannel, int driverChannel);
/* GLOBAL: HST 0x00070EF1 */
extern int __cdecl AIL_true_sequence_channel(Sequence *sequence, int sequenceChannel);
/* GLOBAL: HST 0x00070FF5 */
extern void __cdecl AIL_send_channel_voice_message(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2);
/* GLOBAL: HST 0x0007108E */
extern void __cdecl AIL_send_sysex_message(MdiDriver *driver, void *sysexMessage);

/* Wave synthesizers: a DIG driver for the samples, an MDI driver whose sequences it plays, and a patch table of
 * 512 entries of 32 bytes. */
/* GLOBAL: HST 0x00071104 */
extern WaveSynth *__cdecl AIL_create_wave_synthesizer(DigDriver *dig, MdiDriver *mdiDriver, void *patchTable, int polyphony);
/* GLOBAL: HST 0x0007120C */
extern void __cdecl AIL_destroy_wave_synthesizer(WaveSynth *synth);

#endif
