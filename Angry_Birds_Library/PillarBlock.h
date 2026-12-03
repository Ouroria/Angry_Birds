
#ifndef ANGRY_BIRD_PILLARBLOCK_H
#define ANGRY_BIRD_PILLARBLOCK_H

#include "Block.h"

class PillarBlock : public Block
{
public:
    PillarBlock();
    ~PillarBlock() override;

    void Update(cyclone::real dt) override;

    bool IsDestructible() const override
    {
        return true;
    }
};

#endif
