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
#include "glvi_cbor_value.h"

static_assert(std::is_nothrow_default_constructible_v<CBORValue>);
static_assert(std::is_nothrow_move_constructible_v<CBORValue>);
static_assert(std::is_copy_constructible_v<CBORValue>);
static_assert(std::is_nothrow_move_assignable_v<CBORValue>);
static_assert(std::is_copy_assignable_v<CBORValue>);

static_assert(std::is_nothrow_constructible_v<CBORValue, CBORUint&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORNint&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORBstr&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORTstr&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORArray&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORMap&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORTag&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORSimple&&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORFloat&&>);

static_assert(std::is_nothrow_constructible_v<CBORValue, CBORUint const&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORNint const&>);
static_assert(std::is_constructible_v<CBORValue, CBORBstr const&>);
static_assert(std::is_constructible_v<CBORValue, CBORTstr const&>);
static_assert(std::is_constructible_v<CBORValue, CBORArray const&>);
static_assert(std::is_constructible_v<CBORValue, CBORMap const&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORTag const&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORSimple const&>);
static_assert(std::is_nothrow_constructible_v<CBORValue, CBORFloat const&>);

static_assert(CBORValue().is_simple());
static_assert(CBORValue(CBORUint()).is_uint());
static_assert(CBORValue(CBORNint()).is_nint());
static_assert(CBORValue(CBORBstr()).is_bstr());
static_assert(CBORValue(CBORTstr()).is_tstr());
static_assert(CBORValue(CBORArray()).is_array());
static_assert(CBORValue(CBORMap()).is_map());
// static_assert(CBORValue(CBORTag(0_cbor, CBORUint())).is_tag());
static_assert(CBORValue(CBORSimple::init<0>()).is_simple());
static_assert(CBORValue(CBORFloat()).is_float());

namespace {
  template <typename... Ts> struct adhoc : Ts... {
    using Ts::operator()...;
  };
  template <typename... Ts> adhoc(Ts...) -> adhoc<Ts...>;
} // namespace

auto CBORValue::move_tag(CBORTag& target) noexcept -> bool {
  using type = CBORTag;
  if (std::holds_alternative<type>(storage)) {
    CBORValue tmp{};
    auto old_storage{std::exchange(storage, tmp.storage)};
    auto old_target{std::exchange(target, std::get<type>(old_storage))};
    return true;
  } else {
    return false;
  }
}

auto CBORValue::to_string() const -> std::string {
  using namespace std::string_literals;
  return std::visit(
      adhoc{
          [](cbor_uint_type auto const& value) -> std::string {
            return value.to_string();
          },
          [](cbor_simple_type auto const& value) -> std::string {
            return value.to_string();
          },
          [](auto const& value) -> std::string { return "<unprintable>"s; },
      },
      storage);
}

[[maybe_unused]]
static void dummy() {
  CBORValue x = CBORUint(0_cbor);
  CBORValue y = CBORBstr{std::byte{0x01}, std::byte{0x02}};
  if (auto opt = y.as_bstr()) {
    (void)*opt;
  }
}

[[maybe_unused]]
char const *_glvi_cbor_value() {
  return "GLVI CBOR VALUE";
}
