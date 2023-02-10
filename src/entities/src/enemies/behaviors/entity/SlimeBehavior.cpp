#include "enemies/behaviors/entity/SlimeBehavior.h"

/*----- Custom slime behaviors ------*/

struct HealthHit : CombatBehavior {
  public:
    HealthHit(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(CollidableEntity& source, CollidableEntity& target) {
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

    CombatResult execute(CollidableEntity& source, CollidableEntity& target) {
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

    const std::array<uint32_t, 6> behavior_choices_;
    std::mt19937 gen_;
    std::uniform_real_distribution<float> dist_;

  public:
    SlimeCombatAi(std::array<uint32_t, 6> behavior_routes)
        : CombatBehavior(), behavior_choices_{ behavior_routes }, gen_(std::random_device()()),
          dist_(0.0, 1.0) {}

    CombatResult execute([[maybe_unused]] CollidableEntity& source, [[maybe_unused]] CollidableEntity& target) {
        return {};
    }
    bool isConditional() override { return true; }

    uint32_t nextIndex(const CombatContext& info) override {
        if (info.target.getHp() == 1) {
            return behavior_choices_[uint32_t(Route::Munch)];
        } else if (info.source.getHp() <= 2) {
            return behavior_choices_[uint32_t(Route::Struggle)];
        }

        float random = dist_(gen_);
        Route route = behavior::chooseRandom(behavior_probability_, random);
        return behavior_choices_[uint32_t(route)];
    }
};

/*----- Behavior generators ------*/
std::unique_ptr<Node<CombatBehavior, CombatContext>> SlimeBehavior::generateCombatBehavior() {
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
    std::array<uint32_t, 6> behavior_indices{
        0, // struggle index
        1, // absorg and destroy index
        2, // rest index
        3, // strong attack index
        4, // normal attack index
        5  // munch index
    };
    SlimeCombatAi root_behavior{ behavior_indices };
    auto root = behavior::toCombatNode(root_behavior);

    // struggle route
    root->addChild(behavior::toCombatNode(struggle));

    // absorb and destroy route
    auto absorb_0 = behavior::toCombatNode(absorb);
    auto absorb_1 = behavior::toCombatNode(absorb);
    auto destroy = behavior::toCombatNode(health_hit);

    absorb_1->addChild(std::move(destroy));
    absorb_0->addChild(std::move(absorb_1));
    root->addChild(std::move(absorb_0));

    // rest route
    root->addChild(behavior::toCombatNode(rest));

    // strong attack route
    root->addChild(behavior::toCombatNode(strong_attack));

    // normal attack route
    root->addChild(behavior::toCombatNode(normal_attack));

    // munch route
    root->addChild(behavior::toCombatNode(munch));

    return root;
}

std::unique_ptr<Node<WorldBehavior, WorldContext>> SlimeBehavior::generateWorldBehavior() {
    return std::unique_ptr<Node<WorldBehavior, WorldContext>>();
}
