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
#include <concepts>
#include <cstdint>
#include <string>

class CBOR_U5 {
  std::uint8_t rsrvd_ : 3 = 0b111;
  std::uint8_t value_ : 5 = 0b00000;

public:
  constexpr CBOR_U5() = default;

  static constexpr auto narrow(auto n) noexcept {
    return static_cast<std::uint8_t>(n);
  }

  constexpr CBOR_U5(std::unsigned_integral auto const n) noexcept
      : value_{narrow(n)} {
  }

  /**
     Static initializer for 5-bit unsigned integers
   */
  template <std::uint8_t N>
  static consteval auto init() -> CBOR_U5
    requires(0 <= N and N <= 31)
  {
    return N;
  }

  auto value() const noexcept {
    return value_;
  }

  auto to_string() const {
    return std::to_string(value_);
  }

  auto to_wstring() const {
    return std::to_wstring(value_);
  }

  friend constexpr auto operator<=>(CBOR_U5 const& a,
                                    CBOR_U5 const& b) noexcept {
    return a.value_ <=> b.value_;
  }

  friend bool operator==(CBOR_U5 const&, CBOR_U5 const&) noexcept = default;
};
