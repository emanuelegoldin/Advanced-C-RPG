#include "Succeeder.h"

Succeeder::Succeeder() {}

Succeeder::~Succeeder() {}

Node::Status Succeeder::update() {
    child_->tick();
    return Status::SUCCESS;
}