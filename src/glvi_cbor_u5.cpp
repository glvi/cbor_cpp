//  -*- mode: c++; coding: utf-8-unix; -*-
//  cbor: Utilities for decoding Concise Binary Object Representation
//  Copyright (C) 2025 GLVI Gesellschaft für Luftverkehrsinformatik mbH.
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or (at
//  your option) any later version.
//
//  This program is distributed in the hope that it will be useful, but
//  WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
//  General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program. If not, see <https://www.gnu.org/licenses/>.
#include "glvi_cbor_u5.h"

static_assert(sizeof(CBOR_U5) == 1);

static_assert(std::is_nothrow_default_constructible_v<CBOR_U5>);
static_assert(std::is_nothrow_move_constructible_v<CBOR_U5>);
static_assert(std::is_nothrow_copy_constructible_v<CBOR_U5>);
static_assert(std::is_nothrow_move_assignable_v<CBOR_U5>);
static_assert(std::is_nothrow_copy_assignable_v<CBOR_U5>);

static_assert(not std::constructible_from<CBOR_U5, signed char>);
static_assert(not std::constructible_from<CBOR_U5, signed short>);
static_assert(not std::constructible_from<CBOR_U5, signed int>);
static_assert(not std::constructible_from<CBOR_U5, signed long>);
static_assert(not std::constructible_from<CBOR_U5, signed long long>);

[[maybe_unused]]
char const *_glvi_cbor_u5() {
  return "GLVI CBOR U5";
}
