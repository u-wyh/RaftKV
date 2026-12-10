#include "kv/state_machine.h"

#include <iostream>
#include <stdexcept>

namespace {

void Require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void Replay(raftkv::StateMachine& state) {
    state.Put("name", "initial");
    state.Put("name", "updated");
    state.Put("deleted", "old");
    Require(state.Delete("deleted"), "existing key was not removed");
    Require(!state.Delete("deleted"), "second delete should report a missing key");
    state.Put("empty", "");
}

}  // namespace

int main() {
    try {
        raftkv::StateMachine first;
        raftkv::StateMachine replayed;
        Replay(first);
        Replay(replayed);

        Require(first.Get("name") == "updated", "put must replace an existing value");
        Require(first.Get("empty") == "", "empty values must be readable");
        Require(!first.Get("deleted"), "delete must remove the key");
        Require(!first.Get("missing"), "a missing key must differ from an empty value");
        for (const auto key : {"name", "empty", "deleted", "missing"}) {
            Require(first.Get(key) == replayed.Get(key), "replay must give the same result");
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
