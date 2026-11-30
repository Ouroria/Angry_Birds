#ifndef ANGRY_BIRD_LEVELBUILDER_H
#define ANGRY_BIRD_LEVELBUILDER_H

#include "../Angry_Birds_Library/SceneObject.h"

class LevelBuilder
{
private:
    SceneObjects& m_sceneObjects;

public:
    LevelBuilder(SceneObjects& _sceneObjects);
    ~LevelBuilder();

    void build();
};

#endif