#include "Slime.h"
#include "Node.h"
#include "Selector.h"

class Attack : public Node {
  public:
    Attack() : Node(){};
    ~Attack(){};
    virtual Node::Status update() override {
        std::srand(std::time(nullptr));
        auto percentage = 1 + std::rand() / ((RAND_MAX + 1u) / 100);
        if (percentage > 50) {
            std::cout << "Regular attack" << std::endl;
            return Status::SUCCESS;
        }
        return Status::FAILURE;
    };
};

class Critical : public Node {
  public:
    virtual Node::Status update() override {
        std::cout << "Critical hit" << std::endl;
        return Status::SUCCESS;
    };
};

void Slime::initBehavior() {
    BehaviorTree combatBehavior = {};
    auto selector = std::make_unique<Selector>();
    selector->insert(std::make_unique<Attack>());
    selector->insert(std::make_unique<Critical>());
    combatBehavior.setRoot(std::move(selector));
    behaviors_["Combat"] = std::move(combatBehavior);
}

Slime::Slime() : Entity() {
    initBehavior();
}

Slime::Slime(const config::Config& initialValues, const ResourceLoader& loader)
    : Entity(initialValues, loader), stats_({ initialValues.value<uint32_t>({ "slime", "hp" }) }) {
    initBehavior();
}

void Slime::update([[maybe_unused]] sf::Time dTime) {}

void Slime::render(sf::RenderTarget& target) {
    target.draw(this->sprite);
}

void Slime::move([[maybe_unused]] sf::Time dTime) {}
