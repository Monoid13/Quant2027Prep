#pragma once

#include <vector>

namespace qp {

// A highlighted run of characters [start, end) drawn in palette colour `color`.
struct HighlightSpan {
    int start = 0;
    int end = 0;
    int color = 0;

    friend bool operator==(const HighlightSpan& a, const HighlightSpan& b)
    {
        return a.start == b.start && a.end == b.end && a.color == b.color;
    }
};

// Paints [start, end) with `color` on top of the existing spans, like a highlighter pen.
// A negative colour erases. The result is sorted, non-overlapping and has neighbouring
// spans of the same colour merged.
std::vector<HighlightSpan> paintSpan(const std::vector<HighlightSpan>& spans, int start, int end, int color);

// Applies the spans in order (later spans win where they overlap) and clips them to
// [0, length) when length is non-negative.
std::vector<HighlightSpan> normalizeSpans(const std::vector<HighlightSpan>& spans, int length = -1);

} // namespace qp
