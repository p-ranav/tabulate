
/*
  __        ___.         .__          __
_/  |______ \_ |__  __ __|  | _____ _/  |_  ____
\   __\__  \ | __ \|  |  \  | \__  \\   __\/ __ \
 |  |  / __ \| \_\ \  |  /  |__/ __ \|  | \  ___/
 |__| (____  /___  /____/|____(____  /__|  \___  >
           \/    \/                \/          \/
Table Maker for Modern C++
https://github.com/p-ranav/tabulate

Licensed under the MIT License <http://opensource.org/licenses/MIT>.
SPDX-License-Identifier: MIT
Copyright (c) 2019 Pranav Srinivas Kumar <pranav.srinivas.kumar@gmail.com>.

Permission is hereby  granted, free of charge, to any  person obtaining a copy
of this software and associated  documentation files (the "Software"), to deal
in the Software  without restriction, including without  limitation the rights
to  use, copy,  modify, merge,  publish, distribute,  sublicense, and/or  sell
copies  of  the Software,  and  to  permit persons  to  whom  the Software  is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE  IS PROVIDED "AS  IS", WITHOUT WARRANTY  OF ANY KIND,  EXPRESS OR
IMPLIED,  INCLUDING BUT  NOT  LIMITED TO  THE  WARRANTIES OF  MERCHANTABILITY,
FITNESS FOR  A PARTICULAR PURPOSE AND  NONINFRINGEMENT. IN NO EVENT  SHALL THE
AUTHORS  OR COPYRIGHT  HOLDERS  BE  LIABLE FOR  ANY  CLAIM,  DAMAGES OR  OTHER
LIABILITY, WHETHER IN AN ACTION OF  CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE  OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstring>
#include <sstream>
#include <string>
#include <tabulate/color.hpp>
#include <tabulate/font_align.hpp>
#include <tabulate/font_style.hpp>
#include <tabulate/utf8.hpp>

#if __cplusplus >= 201703L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L)
#include <optional>
#else
#include <tabulate/optional_lite.hpp>
#endif

#include <vector>

namespace tabulate {

#if __cplusplus >= 201703L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L)
using std::optional;
#else
using nonstd::optional;
#endif

class Format {
public:
  Format &width(size_t value) {
    width_ = value;
    touch();
    return *this;
  }

  // Number of spaces to prepend to every line of the rendered table. Only
  // consulted on the table's own format (table.format().indent(n)); row- and
  // cell-level values have no effect.
  Format &indent(size_t value) {
    indent_ = value;
    touch();
    return *this;
  }

  Format &height(size_t value) {
    height_ = value;
    touch();
    return *this;
  }

  Format &padding(size_t value) {
    padding_left_ = value;
    padding_right_ = value;
    padding_top_ = value;
    padding_bottom_ = value;
    touch();
    return *this;
  }

  Format &padding_left(size_t value) {
    padding_left_ = value;
    touch();
    return *this;
  }

  Format &padding_right(size_t value) {
    padding_right_ = value;
    touch();
    return *this;
  }

  Format &padding_top(size_t value) {
    padding_top_ = value;
    touch();
    return *this;
  }

  Format &padding_bottom(size_t value) {
    padding_bottom_ = value;
    touch();
    return *this;
  }

  Format &border(const std::string &value) {
    border_left_ = value;
    border_right_ = value;
    border_top_ = value;
    border_bottom_ = value;
    touch();
    return *this;
  }

  Format &border_color(Color value) {
    border_left_color_ = value;
    border_right_color_ = value;
    border_top_color_ = value;
    border_bottom_color_ = value;
    touch();
    return *this;
  }

  Format &border_background_color(Color value) {
    border_left_background_color_ = value;
    border_right_background_color_ = value;
    border_top_background_color_ = value;
    border_bottom_background_color_ = value;
    touch();
    return *this;
  }

  Format &border_style(const std::vector<FontStyle> &value) {
    border_left_style_ = value;
    border_right_style_ = value;
    border_top_style_ = value;
    border_bottom_style_ = value;
    touch();
    return *this;
  }

  Format &border_left(const std::string &value) {
    border_left_ = value;
    touch();
    return *this;
  }

  Format &border_left_color(Color value) {
    border_left_color_ = value;
    touch();
    return *this;
  }

  Format &border_left_background_color(Color value) {
    border_left_background_color_ = value;
    touch();
    return *this;
  }

  Format &border_left_style(const std::vector<FontStyle> &value) {
    border_left_style_ = value;
    touch();
    return *this;
  }

  Format &border_right(const std::string &value) {
    border_right_ = value;
    touch();
    return *this;
  }

  Format &border_right_color(Color value) {
    border_right_color_ = value;
    touch();
    return *this;
  }

  Format &border_right_background_color(Color value) {
    border_right_background_color_ = value;
    touch();
    return *this;
  }

  Format &border_right_style(const std::vector<FontStyle> &value) {
    border_right_style_ = value;
    touch();
    return *this;
  }

  Format &border_top(const std::string &value) {
    border_top_ = value;
    touch();
    return *this;
  }

  Format &border_top_color(Color value) {
    border_top_color_ = value;
    touch();
    return *this;
  }

  Format &border_top_background_color(Color value) {
    border_top_background_color_ = value;
    touch();
    return *this;
  }

  Format &border_top_style(const std::vector<FontStyle> &value) {
    border_top_style_ = value;
    touch();
    return *this;
  }

  Format &border_bottom(const std::string &value) {
    border_bottom_ = value;
    touch();
    return *this;
  }

  Format &border_bottom_color(Color value) {
    border_bottom_color_ = value;
    touch();
    return *this;
  }

  Format &border_bottom_background_color(Color value) {
    border_bottom_background_color_ = value;
    touch();
    return *this;
  }

  Format &border_bottom_style(const std::vector<FontStyle> &value) {
    border_bottom_style_ = value;
    touch();
    return *this;
  }

  Format &show_border() {
    show_border_top_ = true;
    show_border_bottom_ = true;
    show_border_left_ = true;
    show_border_right_ = true;
    touch();
    return *this;
  }

  Format &hide_border() {
    show_border_top_ = false;
    show_border_bottom_ = false;
    show_border_left_ = false;
    show_border_right_ = false;
    touch();
    return *this;
  }

  Format &show_border_top() {
    show_border_top_ = true;
    touch();
    return *this;
  }

  Format &hide_border_top() {
    show_border_top_ = false;
    touch();
    return *this;
  }

  Format &show_border_bottom() {
    show_border_bottom_ = true;
    touch();
    return *this;
  }

  Format &hide_border_bottom() {
    show_border_bottom_ = false;
    touch();
    return *this;
  }

  Format &show_border_left() {
    show_border_left_ = true;
    touch();
    return *this;
  }

  Format &hide_border_left() {
    show_border_left_ = false;
    touch();
    return *this;
  }

  Format &show_border_right() {
    show_border_right_ = true;
    touch();
    return *this;
  }

  Format &hide_border_right() {
    show_border_right_ = false;
    touch();
    return *this;
  }

  Format& show_row_separator() {
    show_border_top_ = true;
    show_row_separator_ = true;
    touch();
    return *this;
  }

  Format &corner(const std::string &value) {
    corner_top_left_ = value;
    corner_top_right_ = value;
    corner_bottom_left_ = value;
    corner_bottom_right_ = value;
    touch();
    return *this;
  }

  Format &corner_color(Color value) {
    corner_top_left_color_ = value;
    corner_top_right_color_ = value;
    corner_bottom_left_color_ = value;
    corner_bottom_right_color_ = value;
    touch();
    return *this;
  }

  Format &corner_background_color(Color value) {
    corner_top_left_background_color_ = value;
    corner_top_right_background_color_ = value;
    corner_bottom_left_background_color_ = value;
    corner_bottom_right_background_color_ = value;
    touch();
    return *this;
  }

  Format &corner_style(const std::vector<FontStyle> &value) {
    corner_top_left_style_ = value;
    corner_top_right_style_ = value;
    corner_bottom_left_style_ = value;
    corner_bottom_right_style_ = value;
    touch();
    return *this;
  }

  Format &corner_top_left(const std::string &value) {
    corner_top_left_ = value;
    touch();
    return *this;
  }

  Format &corner_top_left_color(Color value) {
    corner_top_left_color_ = value;
    touch();
    return *this;
  }

  Format &corner_top_left_background_color(Color value) {
    corner_top_left_background_color_ = value;
    touch();
    return *this;
  }

  Format &corner_top_left_style(const std::vector<FontStyle> &value) {
    corner_top_left_style_ = value;
    touch();
    return *this;
  }

  Format &corner_top_right(const std::string &value) {
    corner_top_right_ = value;
    touch();
    return *this;
  }

  Format &corner_top_right_color(Color value) {
    corner_top_right_color_ = value;
    touch();
    return *this;
  }

  Format &corner_top_right_background_color(Color value) {
    corner_top_right_background_color_ = value;
    touch();
    return *this;
  }

  Format &corner_top_right_style(const std::vector<FontStyle> &value) {
    corner_top_right_style_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_left(const std::string &value) {
    corner_bottom_left_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_left_color(Color value) {
    corner_bottom_left_color_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_left_background_color(Color value) {
    corner_bottom_left_background_color_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_left_style(const std::vector<FontStyle> &value) {
    corner_bottom_left_style_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_right(const std::string &value) {
    corner_bottom_right_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_right_color(Color value) {
    corner_bottom_right_color_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_right_background_color(Color value) {
    corner_bottom_right_background_color_ = value;
    touch();
    return *this;
  }

  Format &corner_bottom_right_style(const std::vector<FontStyle> &value) {
    corner_bottom_right_style_ = value;
    touch();
    return *this;
  }

  Format &column_separator(const std::string &value) {
    column_separator_ = value;
    touch();
    return *this;
  }

  Format &column_separator_color(Color value) {
    column_separator_color_ = value;
    touch();
    return *this;
  }

  Format &column_separator_background_color(Color value) {
    column_separator_background_color_ = value;
    touch();
    return *this;
  }

  Format &font_align(FontAlign value) {
    font_align_ = value;
    touch();
    return *this;
  }

  Format &font_style(const std::vector<FontStyle> &style) {
    if (font_style_.has_value()) {
      for (auto &s : style)
        font_style_->push_back(s);
    } else {
      font_style_ = style;
    }
    touch();
    return *this;
  }

  Format &font_color(Color value) {
    font_color_ = value;
    touch();
    return *this;
  }

  Format &font_background_color(Color value) {
    font_background_color_ = value;
    touch();
    return *this;
  }

  Format &color(Color value) {
    font_color(value);
    border_color(value);
    corner_color(value);
    touch();
    return *this;
  }

  Format &background_color(Color value) {
    font_background_color(value);
    border_background_color(value);
    corner_background_color(value);
    touch();
    return *this;
  }

  Format &multi_byte_characters(bool value) {
    multi_byte_characters_ = value;
    touch();
    return *this;
  }

  Format &locale(const std::string &value) {
    locale_ = value;
    touch();
    return *this;
  }

  enum class TrimMode {
    kNone = 0,
    kLeft = 1 << 0,
    kRight = 1 << 1,
    kBoth = kLeft | kRight,
  };

  Format &trim_mode(TrimMode trim_mode) {
    trim_mode_ = trim_mode;
    touch();
    return *this;
  }

  // Apply word wrap
  // Given an input string and a line length, this will insert \n
  // in strategic places in input string and apply word wrapping
  static std::string word_wrap(const std::string &str, size_t width, const std::string &locale,
                               bool is_multi_byte_character_support_enabled) {
    if (width == 0)
      return str;

    std::vector<std::string> words = explode_string(str, {" ", "-", "\t"});
    size_t current_line_length = 0;
    std::string result;

    for (size_t i = 0; i < words.size(); ++i) {
      std::string word = words[i];
      auto word_length = get_sequence_length(word, locale, is_multi_byte_character_support_enabled);
      // If adding the new word to the current line would be too long,
      // then put it on a new line (and split it up if it's too long).
      if (current_line_length + word_length > width) {
        // Only move down to a new line if we have text on the current line.
        // Avoids situation where wrapped whitespace causes emptylines in text.
        if (current_line_length > 0) {
          result += '\n';
          current_line_length = 0;
        }

        // If the current word is too long to fit on a line even on it's own
        // then split the word up.
        while (word_length > width) {
          // Split on a character boundary, not a byte offset, so multi-byte
          // sequences (e.g. CJK text) aren't cut in half.
          const auto split_width = width > 1 ? width - 1 : width;
          auto split_at = byte_offset_for_width(word, locale, is_multi_byte_character_support_enabled,
                                                split_width);
          const auto prefix = word.substr(0, split_at);
          result += prefix;
          // A wide character can use all of the available space on its own.
          if (width > 1 &&
              get_sequence_length(prefix, locale, is_multi_byte_character_support_enabled) < width)
            result += '-';
          word = word.substr(split_at);
          result += '\n';
          word_length = get_sequence_length(word, locale, is_multi_byte_character_support_enabled);
        }

        // Remove leading whitespace from the word so the new line starts flush
        // to the left.
        word = trim_left(word);
        word_length = get_sequence_length(word, locale, is_multi_byte_character_support_enabled);
      }
      result += word;
      current_line_length += word_length;
    }
    return result;
  }

  static std::vector<std::string> split_lines(const std::string &text, const std::string &delimiter,
                                              const std::string &locale,
                                              bool is_multi_byte_character_support_enabled) {
    std::vector<std::string> result{};
    // Index-based scan instead of copying `text` into a mutable buffer and
    // repeatedly erase()-ing its front: erase() shifts the whole remainder
    // left, making that approach O(n^2) in the number of lines.
    size_t start = 0;
    size_t pos;
    while ((pos = text.find(delimiter, start)) != std::string::npos) {
      result.push_back(text.substr(start, pos - start));
      start = pos + delimiter.length();
    }
    std::string tail = text.substr(start);
    if (get_sequence_length(tail, locale, is_multi_byte_character_support_enabled))
      result.push_back(std::move(tail));
    return result;
  };

  template <typename T> static bool values_equal(const T &lhs, const T &rhs) { return lhs == rhs; }

  static bool values_equal(const std::string &lhs, const std::string &rhs) {
    return lhs.compare(rhs) == 0;
  }

  static bool values_equal(const std::vector<FontStyle> &lhs, const std::vector<FontStyle> &rhs) {
    return lhs.size() == rhs.size() &&
           (lhs.empty() ||
            std::memcmp(lhs.data(), rhs.data(), lhs.size() * sizeof(FontStyle)) == 0);
  }

  template <typename T> static bool optional_equal(const optional<T> &lhs, const optional<T> &rhs) {
    if (lhs.has_value() != rhs.has_value())
      return false;
    return !lhs.has_value() || values_equal(*lhs, *rhs);
  }

  // Clears every field in `target` that is still identical to `previous`.
  //
  // Row/Cell cache their effective format by merging their own overrides with
  // their parent's format. That cache must not freeze fields the caller never
  // explicitly overrode, or later changes to an ancestor's format (e.g.
  // table.format().hide_border_bottom() after printing once) would be
  // silently ignored. Before re-merging, this resets any field that still
  // matches the snapshot taken at the last merge, so unmodified fields go
  // back to tracking the parent while explicit overrides are preserved.
  static void reset_inherited_fields(Format &target, const Format &previous) {
#define TABULATE_RESET_IF_UNCHANGED(field)                                                         \
  if (optional_equal(target.field, previous.field))                                                \
  target.field.reset()
    TABULATE_RESET_IF_UNCHANGED(width_);
    TABULATE_RESET_IF_UNCHANGED(indent_);
    TABULATE_RESET_IF_UNCHANGED(height_);
    TABULATE_RESET_IF_UNCHANGED(font_align_);
    TABULATE_RESET_IF_UNCHANGED(font_style_);
    TABULATE_RESET_IF_UNCHANGED(font_color_);
    TABULATE_RESET_IF_UNCHANGED(font_background_color_);
    TABULATE_RESET_IF_UNCHANGED(padding_left_);
    TABULATE_RESET_IF_UNCHANGED(padding_top_);
    TABULATE_RESET_IF_UNCHANGED(padding_right_);
    TABULATE_RESET_IF_UNCHANGED(padding_bottom_);
    TABULATE_RESET_IF_UNCHANGED(border_left_);
    TABULATE_RESET_IF_UNCHANGED(border_left_color_);
    TABULATE_RESET_IF_UNCHANGED(border_left_background_color_);
    TABULATE_RESET_IF_UNCHANGED(border_left_style_);
    TABULATE_RESET_IF_UNCHANGED(border_top_);
    TABULATE_RESET_IF_UNCHANGED(border_top_color_);
    TABULATE_RESET_IF_UNCHANGED(border_top_background_color_);
    TABULATE_RESET_IF_UNCHANGED(border_top_style_);
    TABULATE_RESET_IF_UNCHANGED(border_bottom_);
    TABULATE_RESET_IF_UNCHANGED(border_bottom_color_);
    TABULATE_RESET_IF_UNCHANGED(border_bottom_background_color_);
    TABULATE_RESET_IF_UNCHANGED(border_bottom_style_);
    TABULATE_RESET_IF_UNCHANGED(border_right_);
    TABULATE_RESET_IF_UNCHANGED(border_right_color_);
    TABULATE_RESET_IF_UNCHANGED(border_right_background_color_);
    TABULATE_RESET_IF_UNCHANGED(border_right_style_);
    TABULATE_RESET_IF_UNCHANGED(show_border_top_);
    TABULATE_RESET_IF_UNCHANGED(show_border_bottom_);
    TABULATE_RESET_IF_UNCHANGED(show_border_left_);
    TABULATE_RESET_IF_UNCHANGED(show_border_right_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_left_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_left_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_left_background_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_left_style_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_right_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_right_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_right_background_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_top_right_style_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_left_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_left_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_left_background_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_left_style_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_right_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_right_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_right_background_color_);
    TABULATE_RESET_IF_UNCHANGED(corner_bottom_right_style_);
    TABULATE_RESET_IF_UNCHANGED(column_separator_);
    TABULATE_RESET_IF_UNCHANGED(column_separator_color_);
    TABULATE_RESET_IF_UNCHANGED(column_separator_background_color_);
    TABULATE_RESET_IF_UNCHANGED(multi_byte_characters_);
    TABULATE_RESET_IF_UNCHANGED(locale_);
    TABULATE_RESET_IF_UNCHANGED(trim_mode_);
    TABULATE_RESET_IF_UNCHANGED(show_row_separator_);
#undef TABULATE_RESET_IF_UNCHANGED
  }

public:
  // Lets Row/Cell::format() cheaply detect "did the parent's format actually
  // change since my last merge?" and skip re-merging (which touches every
  // field) when it didn't -- the common case when printing a table more
  // than once, or rendering the same cell multiple times within one print.
  // Short-circuits on the first differing field, same as reset_inherited_fields.
  bool operator==(const Format &other) const {
#define TABULATE_FIELD_EQUAL(field)                                                                \
  if (!optional_equal(field, other.field))                                                         \
  return false
    TABULATE_FIELD_EQUAL(width_);
    TABULATE_FIELD_EQUAL(indent_);
    TABULATE_FIELD_EQUAL(height_);
    TABULATE_FIELD_EQUAL(font_align_);
    TABULATE_FIELD_EQUAL(font_style_);
    TABULATE_FIELD_EQUAL(font_color_);
    TABULATE_FIELD_EQUAL(font_background_color_);
    TABULATE_FIELD_EQUAL(padding_left_);
    TABULATE_FIELD_EQUAL(padding_top_);
    TABULATE_FIELD_EQUAL(padding_right_);
    TABULATE_FIELD_EQUAL(padding_bottom_);
    TABULATE_FIELD_EQUAL(border_left_);
    TABULATE_FIELD_EQUAL(border_left_color_);
    TABULATE_FIELD_EQUAL(border_left_background_color_);
    TABULATE_FIELD_EQUAL(border_left_style_);
    TABULATE_FIELD_EQUAL(border_top_);
    TABULATE_FIELD_EQUAL(border_top_color_);
    TABULATE_FIELD_EQUAL(border_top_background_color_);
    TABULATE_FIELD_EQUAL(border_top_style_);
    TABULATE_FIELD_EQUAL(border_bottom_);
    TABULATE_FIELD_EQUAL(border_bottom_color_);
    TABULATE_FIELD_EQUAL(border_bottom_background_color_);
    TABULATE_FIELD_EQUAL(border_bottom_style_);
    TABULATE_FIELD_EQUAL(border_right_);
    TABULATE_FIELD_EQUAL(border_right_color_);
    TABULATE_FIELD_EQUAL(border_right_background_color_);
    TABULATE_FIELD_EQUAL(border_right_style_);
    TABULATE_FIELD_EQUAL(show_border_top_);
    TABULATE_FIELD_EQUAL(show_border_bottom_);
    TABULATE_FIELD_EQUAL(show_border_left_);
    TABULATE_FIELD_EQUAL(show_border_right_);
    TABULATE_FIELD_EQUAL(corner_top_left_);
    TABULATE_FIELD_EQUAL(corner_top_left_color_);
    TABULATE_FIELD_EQUAL(corner_top_left_background_color_);
    TABULATE_FIELD_EQUAL(corner_top_left_style_);
    TABULATE_FIELD_EQUAL(corner_top_right_);
    TABULATE_FIELD_EQUAL(corner_top_right_color_);
    TABULATE_FIELD_EQUAL(corner_top_right_background_color_);
    TABULATE_FIELD_EQUAL(corner_top_right_style_);
    TABULATE_FIELD_EQUAL(corner_bottom_left_);
    TABULATE_FIELD_EQUAL(corner_bottom_left_color_);
    TABULATE_FIELD_EQUAL(corner_bottom_left_background_color_);
    TABULATE_FIELD_EQUAL(corner_bottom_left_style_);
    TABULATE_FIELD_EQUAL(corner_bottom_right_);
    TABULATE_FIELD_EQUAL(corner_bottom_right_color_);
    TABULATE_FIELD_EQUAL(corner_bottom_right_background_color_);
    TABULATE_FIELD_EQUAL(corner_bottom_right_style_);
    TABULATE_FIELD_EQUAL(column_separator_);
    TABULATE_FIELD_EQUAL(column_separator_color_);
    TABULATE_FIELD_EQUAL(column_separator_background_color_);
    TABULATE_FIELD_EQUAL(multi_byte_characters_);
    TABULATE_FIELD_EQUAL(locale_);
    TABULATE_FIELD_EQUAL(trim_mode_);
    TABULATE_FIELD_EQUAL(show_row_separator_);
#undef TABULATE_FIELD_EQUAL
    return true;
  }

  bool operator!=(const Format &other) const { return !(*this == other); }

  // Monotonically increases whenever any setter runs (including transitively,
  // e.g. color() calling font_color()/border_color()/corner_color()) or a
  // merge() produces a new combined Format. Cell/Row::format() compare this
  // against a saved snapshot to detect "did anything upstream change" in O(1)
  // instead of comparing every field.
  size_t generation() const { return generation_; }

private:
  // Merge two formats
  // first has higher precedence
  // e.g., first = cell-level formatting and
  // second = row-level formatting
  // Result has attributes of both with cell-level
  // formatting taking precedence
  static Format merge(Format first, Format second) {
    Format result;

    // Width and height
    if (first.width_.has_value())
      result.width_ = first.width_;
    else
      result.width_ = second.width_;

    if (first.indent_.has_value())
      result.indent_ = first.indent_;
    else
      result.indent_ = second.indent_;

    if (first.height_.has_value())
      result.height_ = first.height_;
    else
      result.height_ = second.height_;

    // Font styling
    if (first.font_align_.has_value())
      result.font_align_ = first.font_align_;
    else
      result.font_align_ = second.font_align_;

    if (first.font_style_.has_value()) {
      // Merge font styles using std::set_union
      std::vector<FontStyle> merged_font_style(first.font_style_->size() +
                                               second.font_style_->size());
#if defined(_WIN32) || defined(_WIN64)
      // Fixes error in Windows - Sequence not ordered
      std::sort(first.font_style_->begin(), first.font_style_->end());
      std::sort(second.font_style_->begin(), second.font_style_->end());
#endif
      std::set_union(first.font_style_->begin(), first.font_style_->end(),
                     second.font_style_->begin(), second.font_style_->end(),
                     merged_font_style.begin());
      result.font_style_ = merged_font_style;
    } else
      result.font_style_ = second.font_style_;

    if (first.font_color_.has_value())
      result.font_color_ = first.font_color_;
    else
      result.font_color_ = second.font_color_;

    if (first.font_background_color_.has_value())
      result.font_background_color_ = first.font_background_color_;
    else
      result.font_background_color_ = second.font_background_color_;

    // Padding
    if (first.padding_left_.has_value())
      result.padding_left_ = first.padding_left_;
    else
      result.padding_left_ = second.padding_left_;

    if (first.padding_top_.has_value())
      result.padding_top_ = first.padding_top_;
    else
      result.padding_top_ = second.padding_top_;

    if (first.padding_right_.has_value())
      result.padding_right_ = first.padding_right_;
    else
      result.padding_right_ = second.padding_right_;

    if (first.padding_bottom_.has_value())
      result.padding_bottom_ = first.padding_bottom_;
    else
      result.padding_bottom_ = second.padding_bottom_;

    // Border
    if (first.border_left_.has_value())
      result.border_left_ = first.border_left_;
    else
      result.border_left_ = second.border_left_;

    if (first.border_left_color_.has_value())
      result.border_left_color_ = first.border_left_color_;
    else
      result.border_left_color_ = second.border_left_color_;

    if (first.border_left_background_color_.has_value())
      result.border_left_background_color_ = first.border_left_background_color_;
    else
      result.border_left_background_color_ = second.border_left_background_color_;

    if (first.border_left_style_.has_value())
      result.border_left_style_ = first.border_left_style_;
    else
      result.border_left_style_ = second.border_left_style_;

    if (first.border_top_.has_value())
      result.border_top_ = first.border_top_;
    else
      result.border_top_ = second.border_top_;

    if (first.border_top_color_.has_value())
      result.border_top_color_ = first.border_top_color_;
    else
      result.border_top_color_ = second.border_top_color_;

    if (first.border_top_background_color_.has_value())
      result.border_top_background_color_ = first.border_top_background_color_;
    else
      result.border_top_background_color_ = second.border_top_background_color_;

    if (first.border_top_style_.has_value())
      result.border_top_style_ = first.border_top_style_;
    else
      result.border_top_style_ = second.border_top_style_;

    if (first.border_bottom_.has_value())
      result.border_bottom_ = first.border_bottom_;
    else
      result.border_bottom_ = second.border_bottom_;

    if (first.border_bottom_color_.has_value())
      result.border_bottom_color_ = first.border_bottom_color_;
    else
      result.border_bottom_color_ = second.border_bottom_color_;

    if (first.border_bottom_background_color_.has_value())
      result.border_bottom_background_color_ = first.border_bottom_background_color_;
    else
      result.border_bottom_background_color_ = second.border_bottom_background_color_;

    if (first.border_bottom_style_.has_value())
      result.border_bottom_style_ = first.border_bottom_style_;
    else
      result.border_bottom_style_ = second.border_bottom_style_;

    if (first.border_right_.has_value())
      result.border_right_ = first.border_right_;
    else
      result.border_right_ = second.border_right_;

    if (first.border_right_color_.has_value())
      result.border_right_color_ = first.border_right_color_;
    else
      result.border_right_color_ = second.border_right_color_;

    if (first.border_right_background_color_.has_value())
      result.border_right_background_color_ = first.border_right_background_color_;
    else
      result.border_right_background_color_ = second.border_right_background_color_;

    if (first.border_right_style_.has_value())
      result.border_right_style_ = first.border_right_style_;
    else
      result.border_right_style_ = second.border_right_style_;

    if (first.show_border_top_.has_value())
      result.show_border_top_ = first.show_border_top_;
    else
      result.show_border_top_ = second.show_border_top_;

    if (first.show_border_bottom_.has_value())
      result.show_border_bottom_ = first.show_border_bottom_;
    else
      result.show_border_bottom_ = second.show_border_bottom_;

    if (first.show_border_left_.has_value())
      result.show_border_left_ = first.show_border_left_;
    else
      result.show_border_left_ = second.show_border_left_;

    if (first.show_border_right_.has_value())
      result.show_border_right_ = first.show_border_right_;
    else
      result.show_border_right_ = second.show_border_right_;

    // Corner
    if (first.corner_top_left_.has_value())
      result.corner_top_left_ = first.corner_top_left_;
    else
      result.corner_top_left_ = second.corner_top_left_;

    if (first.corner_top_left_color_.has_value())
      result.corner_top_left_color_ = first.corner_top_left_color_;
    else
      result.corner_top_left_color_ = second.corner_top_left_color_;

    if (first.corner_top_left_background_color_.has_value())
      result.corner_top_left_background_color_ = first.corner_top_left_background_color_;
    else
      result.corner_top_left_background_color_ = second.corner_top_left_background_color_;

    if (first.corner_top_left_style_.has_value())
      result.corner_top_left_style_ = first.corner_top_left_style_;
    else
      result.corner_top_left_style_ = second.corner_top_left_style_;

    if (first.corner_top_right_.has_value())
      result.corner_top_right_ = first.corner_top_right_;
    else
      result.corner_top_right_ = second.corner_top_right_;

    if (first.corner_top_right_color_.has_value())
      result.corner_top_right_color_ = first.corner_top_right_color_;
    else
      result.corner_top_right_color_ = second.corner_top_right_color_;

    if (first.corner_top_right_background_color_.has_value())
      result.corner_top_right_background_color_ = first.corner_top_right_background_color_;
    else
      result.corner_top_right_background_color_ = second.corner_top_right_background_color_;

    if (first.corner_top_right_style_.has_value())
      result.corner_top_right_style_ = first.corner_top_right_style_;
    else
      result.corner_top_right_style_ = second.corner_top_right_style_;

    if (first.corner_bottom_left_.has_value())
      result.corner_bottom_left_ = first.corner_bottom_left_;
    else
      result.corner_bottom_left_ = second.corner_bottom_left_;

    if (first.corner_bottom_left_color_.has_value())
      result.corner_bottom_left_color_ = first.corner_bottom_left_color_;
    else
      result.corner_bottom_left_color_ = second.corner_bottom_left_color_;

    if (first.corner_bottom_left_background_color_.has_value())
      result.corner_bottom_left_background_color_ = first.corner_bottom_left_background_color_;
    else
      result.corner_bottom_left_background_color_ = second.corner_bottom_left_background_color_;

    if (first.corner_bottom_left_style_.has_value())
      result.corner_bottom_left_style_ = first.corner_bottom_left_style_;
    else
      result.corner_bottom_left_style_ = second.corner_bottom_left_style_;

    if (first.corner_bottom_right_.has_value())
      result.corner_bottom_right_ = first.corner_bottom_right_;
    else
      result.corner_bottom_right_ = second.corner_bottom_right_;

    if (first.corner_bottom_right_color_.has_value())
      result.corner_bottom_right_color_ = first.corner_bottom_right_color_;
    else
      result.corner_bottom_right_color_ = second.corner_bottom_right_color_;

    if (first.corner_bottom_right_background_color_.has_value())
      result.corner_bottom_right_background_color_ = first.corner_bottom_right_background_color_;
    else
      result.corner_bottom_right_background_color_ = second.corner_bottom_right_background_color_;

    if (first.corner_bottom_right_style_.has_value())
      result.corner_bottom_right_style_ = first.corner_bottom_right_style_;
    else
      result.corner_bottom_right_style_ = second.corner_bottom_right_style_;

    if (first.column_separator_.has_value())
      result.column_separator_ = first.column_separator_;
    else
      result.column_separator_ = second.column_separator_;

    if (first.column_separator_color_.has_value())
      result.column_separator_color_ = first.column_separator_color_;
    else
      result.column_separator_color_ = second.column_separator_color_;

    if (first.column_separator_background_color_.has_value())
      result.column_separator_background_color_ = first.column_separator_background_color_;
    else
      result.column_separator_background_color_ = second.column_separator_background_color_;

    // Internationlization
    if (first.multi_byte_characters_.has_value())
      result.multi_byte_characters_ = first.multi_byte_characters_;
    else
      result.multi_byte_characters_ = second.multi_byte_characters_;

    if (first.locale_.has_value())
      result.locale_ = first.locale_;
    else
      result.locale_ = second.locale_;

    if (first.trim_mode_.has_value())
      result.trim_mode_ = first.trim_mode_;
    else
      result.trim_mode_ = second.trim_mode_;

    if (first.show_row_separator_.has_value())
		  result.show_row_separator_ = first.show_row_separator_;
	  else
		  result.show_row_separator_ = second.show_row_separator_;

    result.touch();
    return result;
  }

private:
  static size_t &generation_counter() {
    static size_t counter = 0;
    return counter;
  }
  void touch() { generation_ = ++generation_counter(); }
  mutable size_t generation_ = 0;

  friend class Cell;
  friend class Row;
  friend class Column;
  friend class TableInternal;
  friend class Printer;
  friend class MarkdownExporter;
  friend class LatexExporter;
  friend class AsciiDocExporter;

  void set_defaults() {
    // NOTE: width and height are not set here
    indent_ = 0;
    font_align_ = FontAlign::left;
    font_style_ = std::vector<FontStyle>{};
    font_color_ = font_background_color_ = Color::none;
    padding_left_ = padding_right_ = 1;
    padding_top_ = padding_bottom_ = 0;
    border_top_ = border_bottom_ = "-";
    border_left_ = border_right_ = "|";
    show_border_left_ = show_border_right_ = show_border_top_ = show_border_bottom_ = true;
    border_top_color_ = border_top_background_color_ = border_bottom_color_ =
        border_bottom_background_color_ = border_left_color_ = border_left_background_color_ =
            border_right_color_ = border_right_background_color_ = Color::none;
    border_top_style_ = border_bottom_style_ = border_left_style_ = border_right_style_ =
        std::vector<FontStyle>{};
    corner_top_left_ = corner_top_right_ = corner_bottom_left_ = corner_bottom_right_ = "+";
    corner_top_left_color_ = corner_top_left_background_color_ = corner_top_right_color_ =
        corner_top_right_background_color_ = corner_bottom_left_color_ =
            corner_bottom_left_background_color_ = corner_bottom_right_color_ =
                corner_bottom_right_background_color_ = Color::none;
    corner_top_left_style_ = corner_top_right_style_ = corner_bottom_left_style_ =
        corner_bottom_right_style_ = std::vector<FontStyle>{};
    column_separator_ = "|";
    column_separator_color_ = column_separator_background_color_ = Color::none;
    multi_byte_characters_ = false;
    locale_ = "";
    trim_mode_ = TrimMode::kBoth;
    show_row_separator_ = false;
  }

  // Helper methods for word wrapping:

  // trim white spaces from the left end of an input string
  static std::string trim_left(const std::string &input_string) {
    size_t i = 0;
    while (i < input_string.size() && std::isspace(static_cast<unsigned char>(input_string[i]))) {
      ++i;
    }
    return input_string.substr(i);
  }

  // trim white spaces from right end of an input string
  static std::string trim_right(const std::string &input_string) {
    size_t end = input_string.size();
    while (end > 0 && std::isspace(static_cast<unsigned char>(input_string[end - 1]))) {
      --end;
    }
    return input_string.substr(0, end);
  }

  // trim white spaces from either end of an input string
  static std::string trim(const std::string &input_string) {
    return trim_left(trim_right(input_string));
  }

  static size_t index_of_any(const std::string &input, size_t start_index,
                             const std::vector<std::string> &split_characters) {
    // Single-pass scan for any of the (single-character) delimiters, instead
    // of a separate input.find() per delimiter. The old approach meant any
    // delimiter that doesn't occur again before the end of the string (e.g.
    // no more '-' or '\t' in typical prose) scanned the *entire* remainder of
    // the string on every call, making word-wrap's caller (explode_string)
    // effectively quadratic in input length.
    std::string delimiters;
    delimiters.reserve(split_characters.size());
    for (auto &c : split_characters)
      if (!c.empty())
        delimiters += c[0];
    return input.find_first_of(delimiters, start_index);
  }

  static std::vector<std::string> explode_string(const std::string &input,
                                                 const std::vector<std::string> &split_characters) {
    std::vector<std::string> result{};
    size_t start_index{0};
    while (true) {
      auto index = index_of_any(input, start_index, split_characters);

      if (index == std::string::npos) {
        result.push_back(input.substr(start_index));
        return result;
      }

      std::string word = input.substr(start_index, index - start_index);
      char next_character = input.substr(index, 1)[0];
      // Unlike whitespace, dashes and the like should stick to the word
      // occurring before it.
      if (isspace(next_character)) {
        result.push_back(word);
        result.push_back(std::string(1, next_character));
      } else {
        result.push_back(word + next_character);
      }
      start_index = index + 1;
    }

    return result;
  }

  // Element width and height
  optional<size_t> width_{};
  optional<size_t> indent_{};
  optional<size_t> height_{};

  // Font styling
  optional<FontAlign> font_align_{};
  optional<std::vector<FontStyle>> font_style_{};
  optional<Color> font_color_{};
  optional<Color> font_background_color_{};

  // Element padding
  optional<size_t> padding_left_{};
  optional<size_t> padding_top_{};
  optional<size_t> padding_right_{};
  optional<size_t> padding_bottom_{};

  // Element border
  optional<bool> show_border_top_{};
  optional<std::string> border_top_{};
  optional<Color> border_top_color_{};
  optional<Color> border_top_background_color_{};
  optional<std::vector<FontStyle>> border_top_style_{};

  optional<bool> show_border_bottom_{};
  optional<std::string> border_bottom_{};
  optional<Color> border_bottom_color_{};
  optional<Color> border_bottom_background_color_{};
  optional<std::vector<FontStyle>> border_bottom_style_{};

  optional<bool> show_border_left_{};
  optional<std::string> border_left_{};
  optional<Color> border_left_color_{};
  optional<Color> border_left_background_color_{};
  optional<std::vector<FontStyle>> border_left_style_{};

  optional<bool> show_border_right_{};
  optional<std::string> border_right_{};
  optional<Color> border_right_color_{};
  optional<Color> border_right_background_color_{};
  optional<std::vector<FontStyle>> border_right_style_{};

  // Element corner
  optional<std::string> corner_top_left_{};
  optional<Color> corner_top_left_color_{};
  optional<Color> corner_top_left_background_color_{};
  optional<std::vector<FontStyle>> corner_top_left_style_{};

  optional<std::string> corner_top_right_{};
  optional<Color> corner_top_right_color_{};
  optional<Color> corner_top_right_background_color_{};
  optional<std::vector<FontStyle>> corner_top_right_style_{};

  optional<std::string> corner_bottom_left_{};
  optional<Color> corner_bottom_left_color_{};
  optional<Color> corner_bottom_left_background_color_{};
  optional<std::vector<FontStyle>> corner_bottom_left_style_{};

  optional<std::string> corner_bottom_right_{};
  optional<Color> corner_bottom_right_color_{};
  optional<Color> corner_bottom_right_background_color_{};
  optional<std::vector<FontStyle>> corner_bottom_right_style_{};

  // Element column separator
  optional<std::string> column_separator_{};
  optional<Color> column_separator_color_{};
  optional<Color> column_separator_background_color_{};

  // Internationalization
  optional<bool> multi_byte_characters_{};
  optional<std::string> locale_{};

  optional<TrimMode> trim_mode_{};

  optional<bool> show_row_separator_{};
};

} // namespace tabulate
