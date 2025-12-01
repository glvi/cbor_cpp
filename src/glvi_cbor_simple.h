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
#pragma once
#include "glvi_cbor_u5.h"
#include <cstdint>
#include <format>

/**
   CBOR major type 7: Simple CBOR values.

   Note: CBOR simple and CBOR float share the same major type.
 */
class CBORSimple {

  CBOR_U5 value;

public:
  constexpr CBORSimple(CBOR_U5 n) : value {n} {
  }

  /**
     Static initializer for 5-bit unsigned integers
   */
  template <std::uint8_t N>
  static consteval auto init() -> CBORSimple
    requires(0 <= N and N <= 23)
  {
    return CBOR_U5::init<N>();
  }

  /**
     Converts a CBOR simple value to a string
   */
  auto to_string() const {
    return std::format("#7.{}", value.to_string());
  }

  /**
     Converts a CBOR simple value to a wide string
   */
  auto to_wstring() const {
    return std::format(L"#7.{}", value.to_wstring());
  }

  friend bool operator==(CBORSimple const&,
                         CBORSimple const&) noexcept = default;

};

constexpr CBORSimple const CBOR_False     = CBORSimple::init<0x14>();
constexpr CBORSimple const CBOR_True      = CBORSimple::init<0x15>();
constexpr CBORSimple const CBOR_Null      = CBORSimple::init<0x16>();
constexpr CBORSimple const CBOR_Undefined = CBORSimple::init<0x17>();

template <typename T>
concept cbor_simple_type = std::is_same_v<std::remove_cvref_t<T>, CBORSimple>;
