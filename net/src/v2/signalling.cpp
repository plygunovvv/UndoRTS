// The consoles' messages in protocol v2 (include/undorts/net/v2/signalling.hpp).

#include <undorts/net/v2/signalling.hpp>

namespace undorts::net::v2 {

Bytes encode_signalling(const std::string_view text) {
    Writer w;
    w.text(1, text);
    return w.take();
}

std::optional<std::string> decode_signalling(const ByteView body) {
    Reader r(body);
    std::string text;
    while (r.next()) {
        if (r.field() == 1) text = r.text();
    }
    if (!r.ok()) return std::nullopt;
    return text;
}

} // namespace undorts::net::v2
