#ifndef NODE_H
#define NODE_H

class Node {

  private:
  public:
    enum class Status { RUNNING, SUCCESS, FAILURE };
    Node();
    ~Node();

    virtual Status update() = 0;
    Status tick();

  protected:
    Status status_ = Status::RUNNING;
};

inline Node::Node(){};

inline Node::~Node(){};

inline Node::Status Node::tick() {
    status_ = update();
    return status_;
};

#endif