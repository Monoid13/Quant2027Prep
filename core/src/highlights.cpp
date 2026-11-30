#include "quantcore/highlights.hpp"

#include <algorithm>
#include <utility>

namespace qp {

std::vector<HighlightSpan> paintSpan(const std::vector<HighlightSpan>& spans, int start, int end, int color)
{
    if (start > end)
        std::swap(start, end);

    std::vector<HighlightSpan> out;
    out.reserve(spans.size() + 2);
    for (const HighlightSpan& s : spans) {
        if (s.end <= s.start)
            continue;
        if (s.end <= start || s.start >= end) {
            out.push_back(s);
            continue;
        }
        if (s.start < start)
            out.push_back({s.start, start, s.color});
        if (s.end > end)
            out.push_back({end, s.end, s.color});
    }
    if (color >= 0 && end > start)
        out.push_back({start, end, color});

    std::sort(out.begin(), out.end(), [](const HighlightSpan& a, const HighlightSpan& b) { return a.start < b.start; });

    std::vector<HighlightSpan> merged;
    for (const HighlightSpan& s : out) {
        if (!merged.empty() && merged.back().end == s.start && merged.back().color == s.color)
            merged.back().end = s.end;
        else
            merged.push_back(s);
    }
    return merged;
}

std::vector<HighlightSpan> normalizeSpans(const std::vector<HighlightSpan>& spans, int length)
{
    std::vector<HighlightSpan> out;
    for (HighlightSpan s : spans) {
        if (length >= 0) {
            s.start = std::clamp(s.start, 0, length);
            s.end = std::clamp(s.end, 0, length);
        }
        if (s.end > s.start && s.color >= 0)
            out = paintSpan(out, s.start, s.end, s.color);
    }
    return out;
}

} // namespace qp
