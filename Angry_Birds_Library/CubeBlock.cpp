#include "pch.h"
#include "CubeBlock.h"

CubeBlock::CubeBlock()
{
    m_body.setMass(1.5f);
    m_body.setPosition(cyclone::Vector3(0.0f, 3.5f, 0.0f));

    m_body.setLinearDamping(1.0f);
    m_body.setAngularDamping(1.0f);

    m_collisionBox.halfSize = cyclone::Vector3(0.5f, 0.5f, 0.5f);
    m_collisionBox.body = &m_body;

    cyclone::Matrix3 inertia;
    inertia.setBlockInertiaTensor(m_collisionBox.halfSize, 1.5f);

    m_body.setInertiaTensor(inertia);
    m_body.calculateDerivedData();
}

CubeBlock::~CubeBlock()
{
}

void CubeBlock::Update(cyclone::real dt)
{
}
