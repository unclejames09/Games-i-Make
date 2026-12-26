#pragma once
#include <SFML/Graphics.hpp>
#include "Componet.h"
#include <string>
#include <memory>

class Entity{
  
    private:
        size_t m_id;
        std::string m_tag;
        bool alive = true;

    public:
        Entity(size_t id, std::string tag);
        size_t getId();
        std::string getTag();
        bool checkAlive();
        void destroy();

        std::shared_ptr<CTransform>cTransform;
        std::shared_ptr<CCircle>cCircle;
        std::shared_ptr<CRect>cRectangle;
        std::shared_ptr< CBoundingBox> cBoundingBox;
        std::shared_ptr<CInput>cInput;

};