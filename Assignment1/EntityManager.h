#pragma once 
#include "Entity.h"
#include <vector>
#include <map>
#include <memory>
#include <string>

class EntityManager{
    private: 
       std::vector <std::shared_ptr<Entity>>entities;
       std::vector<std::shared_ptr<Entity>>pendingEntities;
       std::map<std::string,std::vector<std::shared_ptr<Entity>>>entitiesByTag;
       size_t m_nextId = 0;

    public:
      std::shared_ptr<Entity> addEntity(std::string tag);
      void update();
      std::vector<std::shared_ptr<Entity>>&  getEntities();
      std::vector<std::shared_ptr<Entity>>&  getEntities(std::string tag);

};