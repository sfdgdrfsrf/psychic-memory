#include <pl/Mod.hpp>

namespace {

class PsychicMemoryMod {
public:
    bool load(pl::mod::ModContext& context) {
        context.logger().info("Psychic Memory native module loaded.");
        context.logger().info("Polymer-to-Bedrock port scaffold: no game hooks are active yet.");
        return true;
    }

    bool enable(pl::mod::ModContext& context) {
        context.logger().info("Psychic Memory enabled.");
        return true;
    }

    bool disable(pl::mod::ModContext& context) {
        context.logger().info("Psychic Memory disabled.");
        return true;
    }

    bool unload(pl::mod::ModContext& context) {
        context.logger().info("Psychic Memory unloaded.");
        return true;
    }
};

} // namespace

PL_REGISTER_MOD(PsychicMemoryMod, PsychicMemoryMod{});
