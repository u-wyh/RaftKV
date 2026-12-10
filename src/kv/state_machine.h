#pragma once

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace raftkv {

// Applies single-node commands in caller-supplied order.
class StateMachine {
public:
    void Put(std::string key, std::string value);
    [[nodiscard]] std::optional<std::string> Get(std::string_view key) const;
    bool Delete(std::string_view key);

private:
    std::map<std::string, std::string, std::less<>> entries_;
};

}  // namespace raftkv
