#include "Entity.h"
#include <string>

Entity::Entity(size_t id, std::string tag) {
    m_id = id;
    m_tag = tag;
}

size_t Entity::getId(){
    return m_id;
}

std::string Entity::getTag(){
    return m_tag;
}

bool Entity::checkAlive(){
    return alive;
}

void Entity::destroy(){
    alive = false;
} 