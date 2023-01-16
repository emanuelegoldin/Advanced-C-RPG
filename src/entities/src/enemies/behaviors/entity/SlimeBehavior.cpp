#include "enemies/behaviors/entity/SlimeBehavior.h"

#include <array>
#include <random>
#include <unordered_map>
#include <utility>

#include <fmt/core.h>

#include "enemies/behaviors/combat/AttackBehavior.h"
#include "enemies/behaviors/combat/BuffBehavior.h"
#include "enemies/behaviors/combat/RestBehavior.h"

/*---- Helper functions -----*/
template <class BehaviorType>
static std::unique_ptr<Node<CombatBehavior, CombatContext>>
toCombatNode(const BehaviorType& behavior) {
    std::unique_ptr<CombatBehavior> action = std::make_unique<BehaviorType>(behavior);
    return std::make_unique<Node<CombatBehavior, CombatContext>>(std::move(action));
}

template <typename T, size_t num_choices>
static T chooseRandom(std::array<std::pair<float, T>, num_choices> choices, float random_value) {
    float offset = 0.0;

    for (const auto& [probability, value] : choices) {
        if ((offset) <= random_value && (offset + probability) >= random_value) {
            return value;
        }
        offset += probability;
    }

    return choices.back().second;
}

/*----- Custom slime behaviors ------*/

struct HealthHit : CombatBehavior {
  public:
    HealthHit(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(Entity& source, Entity& target) {
        uint32_t damage = source.getHp();
        uint32_t direct_damage = target.receiveDamage(damage);

        return { .action_name = getActionName(),
                 .action_result = fmt::format("The {} performs attack {} and inflicts {} damage.",
                                              source.getName(), damage, direct_damage) };
    }
};

struct Munch : CombatBehavior {
  public:
    Munch(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(Entity& source, Entity& target) {
        uint32_t damage = source.getBaseAttackValue() + 1;
        uint32_t direct_damage = target.receiveDamage(damage);

        uint32_t heal_amount = direct_damage;
        source.setHp(source.getHp() + heal_amount);

        return { .action_name = getActionName(),
                 .action_result =
                     fmt::format("The {} performs attack {}, inflicts {} damage\nand heals by {}.",
                                 source.getName(), damage, direct_damage, heal_amount) };
    }
};

struct SlimeCombatAi : CombatBehavior {
  public:
    enum class Route : uint32_t {
        Struggle,
        AbsorbAndDestroy,
        Rest,
        StrongAttack,
        NormalAttack,
        Munch
    };

  private:
    const static inline std::array<std::pair<float, Route>, 4> behavior_probability_{
        std::make_pair(0.2f, Route::AbsorbAndDestroy),
        { 0.1f, Route::Rest },
        { 0.3f, Route::StrongAttack },
        { 0.4f, Route::NormalAttack }
    };

    const std::unordered_map<Route, uint32_t> behavior_choices_;
    std::mt19937 gen_;
    std::uniform_real_distribution<float> dist_;

  public:
    SlimeCombatAi(std::unordered_map<Route, uint32_t> behavior_routes)
        : CombatBehavior(), behavior_choices_{ behavior_routes }, gen_(std::random_device()()),
          dist_(0.0, 1.0) {}

    CombatResult execute([[maybe_unused]] Entity& source, [[maybe_unused]] Entity& target) {
        return {};
    }
    bool isConditional() override { return true; }

    uint32_t nextIndex(const CombatContext& info) override {
        if (info.target.getHp() == 1) {
            return behavior_choices_.at(Route::Munch);
        } else if (info.source.getHp() <= 2) {
            return behavior_choices_.at(Route::Struggle);
        }

        float random = dist_(gen_);
        Route route = chooseRandom(behavior_probability_, random);
        return behavior_choices_.at(route);
    }
};

/*----- Behavior generators ------*/
std::unique_ptr<Node<CombatBehavior, CombatContext>> generateCombatBehavior() {
    // set up sub behaviors
    AttackBehavior strong_attack{ "strong attack", 90 };
    strong_attack.accuracy = 0.8f;
    strong_attack.attack_modifier = +1;
    strong_attack.crit_chance = 0.05f;
    strong_attack.crit_multiplier = 2;

    AttackBehavior normal_attack{ "normal attack", 30 };
    normal_attack.accuracy = 0.95f;
    normal_attack.attack_modifier = +0;
    normal_attack.crit_chance = 0.1f;
    normal_attack.crit_multiplier = 2;

    RestBehavior rest{ "rest", 99 };

    BuffBehavior absorb{ "absorb energy", 20 };
    absorb.heal_amount = 5;
    absorb.shield_amount = 0;
    absorb.is_permanent_shield = false;

    BuffBehavior struggle{ "struggle", 10 };
    struggle.heal_amount = 2;
    struggle.shield_amount = 1;
    struggle.is_permanent_shield = false;

    HealthHit health_hit{ "health hit", 90 };
    Munch munch{ "munch", 10 };

    // create root behavior
    std::unordered_map<SlimeCombatAi::Route, uint32_t> behavior_indices{
        { SlimeCombatAi::Route::Struggle, 0 },     { SlimeCombatAi::Route::AbsorbAndDestroy, 1 },
        { SlimeCombatAi::Route::Rest, 2 },         { SlimeCombatAi::Route::StrongAttack, 3 },
        { SlimeCombatAi::Route::NormalAttack, 4 }, { SlimeCombatAi::Route::Munch, 5 }
    };
    SlimeCombatAi root_behavior{ behavior_indices };
    auto root = toCombatNode(root_behavior);

    // struggle route
    root->addChild(toCombatNode(struggle));

    // absorb and destroy route
    auto absorb_0 = toCombatNode(absorb);
    auto absorb_1 = toCombatNode(absorb);
    auto destroy = toCombatNode(health_hit);

    absorb_1->addChild(std::move(destroy));
    absorb_0->addChild(std::move(absorb_1));
    root->addChild(std::move(absorb_0));

    // rest route
    root->addChild(toCombatNode(rest));

    // strong attack route
    root->addChild(toCombatNode(strong_attack));

    // normal attack route
    root->addChild(toCombatNode(normal_attack));

    // munch route
    root->addChild(toCombatNode(munch));

    return root;
}

std::unique_ptr<Node<WorldBehavior, WorldContext>> generateWorldBehavior() {
    return std::unique_ptr<Node<WorldBehavior, WorldContext>>();
}
