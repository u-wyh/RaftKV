#include "kv/state_machine.h"

#include <utility>

namespace raftkv {

void StateMachine::Put(std::string key, std::string value) {
    entries_.insert_or_assign(std::move(key), std::move(value));
}

std::optional<std::string> StateMachine::Get(std::string_view key) const {
    const auto entry = entries_.find(key);
    if (entry == entries_.end()) {
        return std::nullopt;
    }
    return entry->second;
}

bool StateMachine::Delete(std::string_view key) {
    const auto entry = entries_.find(key);
    if (entry == entries_.end()) {
        return false;
    }
    entries_.erase(entry);
    return true;
}

}  // namespace raftkv
