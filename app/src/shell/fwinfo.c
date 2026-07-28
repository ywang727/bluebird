/*
 * Copyright (c) 2026 Antigravity
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/shell/shell.h>
#include "app_version.h"

static int cmd_fwinfo(const struct shell *sh, size_t argc, char **argv) {
    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    shell_print(sh, "Firmware Version: %s", APP_VERSION_STR);
    shell_print(sh, "Git Commit Hash:  %s", GIT_COMMIT_HASH);

    return 0;
}

SHELL_CMD_REGISTER(fwinfo, NULL, "Show firmware version and git commit hash", cmd_fwinfo);
