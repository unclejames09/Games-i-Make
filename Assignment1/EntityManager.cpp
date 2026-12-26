#include "EntityManager.h"
#include <algorithm>

std::shared_ptr<Entity> EntityManager::addEntity(std::string tag){
    auto entity = std::make_shared<Entity>(m_nextId,tag);
    m_nextId++;
    pendingEntities.push_back(entity);
    return entity;
}

void EntityManager::update(){
    for (auto e : pendingEntities){
        entities.push_back(e);
        entitiesByTag[e->getTag()].push_back(e);
    }
    pendingEntities.clear();

    // true means "remove this one"
    auto isDead = [](const std::shared_ptr<Entity>& e){
        return !e->checkAlive();
    };

    // remove dead entities from the main list
    entities.erase(std::remove_if(entities.begin(), entities.end(), isDead), entities.end());

    // and from every tag list (& so we change the real vector)
    for (auto& pair : entitiesByTag){
        auto& list = pair.second;
        list.erase(std::remove_if(list.begin(), list.end(), isDead), list.end());
    }
}

std::vector<std::shared_ptr<Entity>>& EntityManager:: getEntities(){
    return entities;
}
std::vector<std::shared_ptr<Entity>>& EntityManager:: getEntities(std::string tag){
    return entitiesByTag[tag];
}