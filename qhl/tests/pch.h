/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef QHL_TESTS_PCH_H
#define QHL_TESTS_PCH_H

// Only generic, header-guarded stdlib headers and gtest go here.
// QHL/hexagon domain headers (qhmath.h, qhblas.h, qhdsp.h, ...) are
// deliberately excluded: they differ per library/test file and bundling
// them into a shared PCH risks leaking symbols/macros into translation
// units that never included them, under -Werror.
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cstdio>
#include <cmath>
#include <complex>
#include <algorithm>
#include <iostream>

#include <gtest/gtest.h>

#endif // QHL_TESTS_PCH_H
