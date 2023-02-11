#include "enemies/behaviors/entity/FinalBossBehavior.h"

struct ArmorPiercing : CombatBehavior {

    ArmorPiercing(const std::string& name, uint32_t initiative)
        : CombatBehavior(name, initiative) {}

    CombatResult execute(CollidableEntity& source, CollidableEntity& target) {
        uint32_t damage = source.getBaseAttackValue() + target.getShieldScore();
        uint32_t direct_damage = target.receiveDamage(damage);

        return { .action_name = getActionName(),
                 .action_result = fmt::format("{} pierces your armor and inflicts\n{} damage.",
                                              source.getName(), direct_damage) };
    }
};

struct HalveLife : CombatBehavior {

    HalveLife(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute(CollidableEntity& source, CollidableEntity& target) {
        uint32_t damage = target.getHp() / 2u + target.getShieldScore();
        uint32_t direct_damage = target.receiveDamage(damage);

        return { .action_name = getActionName(),
                 .action_result =
                     fmt::format("{} discounts your life by 50%\n and delas {} damage.",
                                 source.getName(), direct_damage) };
    }
};

struct Aim : CombatBehavior {
    Aim(const std::string& name, uint32_t initiative) : CombatBehavior(name, initiative) {}

    CombatResult execute([[maybe_unused]] CollidableEntity& source,
                         [[maybe_unused]] CollidableEntity& target) {
        return { .action_name = getActionName(),
                 .action_result =
                     fmt::format("{} prepares to launch a powerful attack.", source.getName()) };
    }
};

struct FinalBossAi : CombatBehavior {
  public:
    enum class Route : uint32_t { Rest, StrongAttack, NormalAttack, Heal, PiercingAttack, HalveHp };

  private:
    const static inline std::array<std::pair<float, Route>, 6> behavior_probability_{
        std::make_pair(0.05f, Route::Rest), { 0.2f, Route::StrongAttack },
        { 0.3f, Route::NormalAttack },      { 0.2f, Route::HalveHp },
        { 0.05f, Route::PiercingAttack },   { 0.2f, Route::Heal },
    };

    const std::array<uint32_t, 6> behavior_choices_;
    std::mt19937 gen_;
    std::uniform_real_distribution<float> dist_;

  public:
    FinalBossAi(std::array<uint32_t, 6> behavior_routes)
        : CombatBehavior(), behavior_choices_{ behavior_routes }, gen_(std::random_device()()),
          dist_(0.0, 1.0) {}

    CombatResult execute([[maybe_unused]] CollidableEntity& source,
                         [[maybe_unused]] CollidableEntity& target) {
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
std::unique_ptr<Node<CombatBehavior, CombatContext>> FinalBossBehavior::generateCombatBehavior() {
    // set up sub behaviors
    AttackBehavior strong_attack{ "strong attack", 90 };
    strong_attack.accuracy = 0.5f;
    strong_attack.attack_modifier = +1;
    strong_attack.crit_chance = 0.5f;
    strong_attack.crit_multiplier = 3;

    AttackBehavior normal_attack{ "normal attack", 30 };
    normal_attack.accuracy = 0.99f;
    normal_attack.attack_modifier = +0;
    normal_attack.crit_chance = 0.1f;
    normal_attack.crit_multiplier = 3;

    RestBehavior rest{ "rest", 99 };

    BuffBehavior heal{ "heal", 20 };
    heal.heal_amount = 15;
    heal.shield_amount = 0;
    heal.is_permanent_shield = false;

    ArmorPiercing piercing{ "piercing attack", 30 };
    HalveLife halve_hp{ "halve hp", 30 };
    Aim aim{ "aim", 1 };

    // create root behavior
    std::array<uint32_t, 6> behavior_indices{
        0, // rest index
        1, // strong attack index
        2, // normal attack index
        3, // halve hp index
        4, // piercing attack index
        5, // heal index
    };
    FinalBossAi root_behavior{ behavior_indices };
    auto root = behavior::toCombatNode(root_behavior);

    // rest route
    root->addChild(behavior::toCombatNode(rest));

    // strong attack route
    root->addChild(behavior::toCombatNode(strong_attack));

    // normal attack route
    root->addChild(behavior::toCombatNode(normal_attack));

    // halve hp route
    auto aim_0 = behavior::toCombatNode(aim);
    auto aim_1 = behavior::toCombatNode(aim);
    auto discount = behavior::toCombatNode(halve_hp);

    aim_1->addChild(std::move(discount));
    aim_0->addChild(std::move(aim_1));
    root->addChild(std::move(aim_0));

    // piercing attack route
    root->addChild(behavior::toCombatNode(piercing));

    // heal index
    root->addChild(behavior::toCombatNode(heal));

    return root;
}
