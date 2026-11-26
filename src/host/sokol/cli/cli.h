/*
 * Copyright (c) 2026 Rumbledethumps
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef _HOST_SOKOL_CLI_CLI_H_
#define _HOST_SOKOL_CLI_CLI_H_

#include <stddef.h>
#include <stdint.h>

#include "host/sokol/app/gfx.h"
#include <stdio.h>

typedef struct
{
    const char *rom, *screenshot, *script;
    bool help;
    const char *installs[16];
    int n_installs;
    const char *drives[10]; /* NAME=FOLDER, VOL_MAX of them */
    int n_drives;
    const char *save_dir;
    int bg_r, bg_g, bg_b;
    bool have_bg;
    int frames;
    bool have_frames;
    double scale;
    bool have_scale;
    gfx_filter_t scale_filter;
    int console_w, console_h; /* --aspect; set only with fixed_aspect */
    bool fixed_aspect;        /* --aspect: the window keeps the console's shape */
    int phi2_khz;  /* 0 leaves the machine's default */
    int code_page; /* 0 leaves the machine's default */
    bool crc;
    bool headless;
    bool console; /* --stdin */
    bool no_mirror;
    bool unpaced; /* --phi2 0 */
    bool mute;
    bool debug;
    bool dap;
    bool credits;
    bool version;
    bool list_options;
    const char *ini;
    uint32_t memseed;
    bool have_memseed;
    uint8_t memfill;
    bool have_memfill;
    bool mtram;
    double mtram_temp;
    bool have_mtram_temp;
    uint32_t mtram_delay;
    bool have_mtram_delay;
    double mtram_ds18b20[8]; /* --mtram-ds18b20, MTRAM_OW_DEVICES of them */
    int n_mtram_ds18b20;
    bool mtram_oled; /* --mtram-oled: an SH1106 for its OLED service */
    char **rom_args; /* the words after "--"; NULL when none was given */
    int n_rom_args;
} cli_options;

void cli_options_init(cli_options *o);

/* Parse argv (argv[0] is the program name) into o, assigning only the options
 * that are present. Returns 0, or 2 after printing a message about a bad or
 * unknown option. Everything after a standalone "--" lands in rom_args rather
 * than being parsed. */
int cli_parse_args(int argc, char **argv, cli_options *o);

/* Print the options to out. The script verbs are script_usage()'s, because
 * cli.c is also linked without script.c; --help prints both. */
void cli_usage(FILE *out, const char *argv0);

/* Print each long option to out, one a line, as --name, with = after the
 * name of one that takes a value. tools/rp6502.py reads it to tell the
 * emulator's options from the options of a test. */
void cli_list_options(FILE *out);

#endif /* _HOST_SOKOL_CLI_CLI_H_ */
