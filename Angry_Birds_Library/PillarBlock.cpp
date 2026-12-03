
#include "pch.h"
#include "PillarBlock.h"

PillarBlock::PillarBlock()
{
    m_body.setMass(3.0f);
    m_body.setPosition(cyclone::Vector3(0.0f, 1.5f, 0.0f));

    m_body.setLinearDamping(1.0f);
    m_body.setAngularDamping(1.0f);
    
    m_collisionBox.halfSize = cyclone::Vector3(0.5f, 1.5f, 0.5f);
    m_collisionBox.body = &m_body;

    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(m_collisionBox.halfSize, 3.0f);
    m_body.setInertiaTensor(inertia);
    m_body.calculateDerivedData();
}

PillarBlock::~PillarBlock()
{
}

void PillarBlock::Update(cyclone::real dt)
{
}
