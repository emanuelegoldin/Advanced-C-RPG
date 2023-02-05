#include "enemies/behaviors/entity/MidBossBehavior.h"

struct Impact : CombatBehavior {
  public:
    Impact(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(Entity& source, Entity& target) {
        uint32_t damage = target.getHp();
        uint32_t direct_damage = target.receiveDamage(damage);
        source.receiveDamage(damage);

        return { .action_name = getActionName(),
                 .action_result =
                     fmt::format("The {} carelessly rushes toward you and inflicts\n{} damage.\nIt "
                                 "also takes {} damage.",
                                 source.getName(), damage, direct_damage, direct_damage) };
    }
};

struct Charge : CombatBehavior {
  public:
    Charge(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(Entity& source, [[maybe_unused]] Entity& target) {
        return { .action_name = getActionName(),
                 .action_result =
                     fmt::format("The {} looks at you menacingly.\nIt is up to something...",
                                 source.getName()) };
    }
};

struct Compact : BuffBehavior {
    Compact(const std::string& name, uint32_t initiative) : BuffBehavior(name, initiative) {
        is_permanent_shield = true;
    }

    CombatResult execute(Entity& source, [[maybe_unused]] Entity& target) {
        // What does permanent_shield actually means?
        if (is_permanent_shield)
            source.setShieldScore(source.getShieldScore() + (++shield_amount));
        return { .action_name = getActionName(),
                 .action_result = fmt::format("The {} is getting denser. Shield increased by {}",
                                              source.getName(), shield_amount) };
    }
};

struct MidBossAi : CombatBehavior {
  public:
    enum class Route : uint32_t { Rest, StrongAttack, NormalAttack, Impact, Compact };

  private:
    const static inline std::array<std::pair<float, Route>, 5> behavior_probability_{
        std::make_pair(0.1f, Route::Impact),
        { 0.1f, Route::Rest },
        { 0.2f, Route::StrongAttack },
        { 0.5f, Route::NormalAttack },
        { 0.1f, Route::Compact }
    };

    const std::array<uint32_t, 6> behavior_choices_;
    std::mt19937 gen_;
    std::uniform_real_distribution<float> dist_;

  public:
    MidBossAi(std::array<uint32_t, 6> behavior_routes)
        : CombatBehavior(), behavior_choices_{ behavior_routes }, gen_(std::random_device()()),
          dist_(0.0, 1.0) {}

    CombatResult execute([[maybe_unused]] Entity& source, [[maybe_unused]] Entity& target) {
        return {};
    }
    bool isConditional() override { return true; }

    uint32_t nextIndex([[maybe_unused]] const CombatContext& info) override {
        float random = dist_(gen_);
        Route route = behavior::chooseRandom(behavior_probability_, random);
        return behavior_choices_[uint32_t(route)];
    }
};

/*----- Behavior generators ------*/
std::unique_ptr<Node<CombatBehavior, CombatContext>> MidBossBehavior::generateCombatBehavior() {
    // set up sub behaviors
    AttackBehavior strong_attack{ "strong attack", 90 };
    strong_attack.accuracy = 0.6f;
    strong_attack.attack_modifier = +3;
    strong_attack.crit_chance = 0.3f;
    strong_attack.crit_multiplier = 2;

    AttackBehavior normal_attack{ "normal attack", 30 };
    normal_attack.accuracy = 0.99f;
    normal_attack.attack_modifier = +0;
    normal_attack.crit_chance = 0.15f;
    normal_attack.crit_multiplier = 2;

    RestBehavior rest{ "rest", 99 };

    Compact compaction{ "compaction", 75 };

    Impact impact{ "impact", 1 };
    Charge charge{ "charge", 99 };

    // create root behavior
    std::array<uint32_t, 6> behavior_indices{
        0, // impact index
        1, // rest index
        2, // strong attack index
        3, // normal attack index
        4, // compact
    };
    MidBossAi root_behavior{ behavior_indices };
    auto root = behavior::toCombatNode(root_behavior);

    // impact route
    auto charging = behavior::toCombatNode(charge);
    auto impact_hit = behavior::toCombatNode(impact);
    charging->addChild(std::move(impact_hit));
    root->addChild(std::move(charging));

    // rest route
    root->addChild(behavior::toCombatNode(rest));

    // strong attack route
    root->addChild(behavior::toCombatNode(strong_attack));

    // normal attack route
    root->addChild(behavior::toCombatNode(normal_attack));

    // compact route
    root->addChild(behavior::toCombatNode(compaction));

    return root;
}
