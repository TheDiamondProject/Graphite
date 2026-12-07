// Copyright (c) 2020 Tom Hancocks
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "libGraphite/rsrc/encoded.hpp"
#include "libGraphite/encoding/macroman/macroman.hpp"

const uint64_t HEADER_SIZE = 26;

auto graphite::rsrc::encoded::validate(const std::shared_ptr<graphite::data::reader>& reader) -> uint32_t
{
  auto version = reader->read_long(4);
  if (version != 0x00010000 && version != 0x00020000) {
    throw std::runtime_error("Unsupported AppleDouble version");
  }

  auto entry_count = reader->read_short(16);
  auto table_size = (uint64_t)entry_count * 12;
  if (table_size > reader->size() - HEADER_SIZE) {
      throw std::runtime_error("AppleDouble entry table extends beyond the file");
  }

  auto found = false;
  uint32_t resource_offset = 0;
  uint32_t resource_length = 0;
  for (uint16_t i = 0; i < entry_count; i++) {
    auto id = reader->read_long();
    auto offset = reader->read_long();
    auto length = reader->read_long();

    if (id == 2) {
        resource_offset = offset;
        resource_length = length;
        found = true;
        break;
    }
  }

  if (!found) {
    throw std::runtime_error("No resource-fork entry (ID 2) found");
  }

  if (resource_offset + resource_length > reader->size()) {
      throw std::runtime_error("Resource-fork entry extends beyond the file");
  }

  // Read to resource
  reader->set_position(resource_offset);
  return resource_length;
}
