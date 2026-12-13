#pragma once

// clang-format off
#define RELOG_EXIT_OK                        0

#define RELOG_EXIT_ERR_MULTIPLE_ERORS        1

#define RELOG_EXIT_ERR_BOOTSTRAP_UNK         8
#define RELOG_EXIT_ERR_BOOTSTRAP_ARG         9

#define RELOG_EXIT_ERR_DECANTER_UNK         16

#define RELOG_EXIT_ERR_INLINER_UNK          32
#define RELOG_EXIT_ERR_INLINER_INCLUDE      33

#define RELOG_EXIT_ERR_LEX_UNK              64

#define RELOG_EXIT_ERR_PARSE_UNK            96

#define RELOG_EXIT_ERR_REFORM_UNK          128

#define RELOG_EXIT_ERR_TIDY_UNK            160
#define RELOG_EXIT_ERR_TIDY_NOVERILOG      161
#define RELOG_EXIT_ERR_TIDY_NONINSTNODE    162

#define RELOG_EXIT_ERR_PIPELINE_UNK        192
// clang-format on
