/*
    Copyright (c) Arnaud BANNIER and Nicolas BODIN.
    Licensed under the MIT License.
    See LICENSE.md in the project root for license information.
*/

#include "ecs/item/tornado.h"
#include "ecs/common/damage_utils.h"
#include "ecs/player/player_components.h"

void TornadoCommand::Execute(entt::registry& registry, entt::entity entity)
{
    Create(registry, entity, m_scene, m_position, m_velocity);
}

void TornadoCommand::Create(
    entt::registry& registry, entt::entity entity, Scene* scene, b2Vec2 position, b2Vec2 velocity)
{
    SpriteGroup* spriteGroup = nullptr;
    SpriteAnimManager* animManager = scene->GetAnimManager();

    uint32_t animId = AnimID_Make(AnimCategory::ITEM, AnimType::TORNADO);

    spriteGroup = animManager->GetSpriteGroup(animId);
    AssertNew(spriteGroup);

    Sprite spriteComponent;
    spriteComponent.texture = spriteGroup->GetTexture();
    spriteComponent.srcRect = *spriteGroup->GetSourceRect(0);
    spriteComponent.dimensions = {
        spriteComponent.srcRect.w / 22.f,
        spriteComponent.srcRect.h / 22.f
    };
    spriteComponent.offset = b2Vec2_zero;

    RenderSortingLayer renderLayer;
    renderLayer.enabled = true;
    renderLayer.layer = LAYER_PLAYER;
    renderLayer.orderInLayer = 1;

    b2BodyId bodyId = CreateBody(entity, scene, position, velocity);

    registry.emplace<NameComponent>(entity, "Tornado");
    registry.emplace<Transform>(entity, b2Body_GetTransform(bodyId));
    registry.emplace<FixedUpdateTransform>(entity, b2Body_GetTransform(bodyId));
    registry.emplace<Rigidbody>(entity, bodyId);
    registry.emplace<Sprite>(entity, spriteComponent);
    registry.emplace<SpriteAnimState>(entity, animId, true);
    registry.emplace<RenderSortingLayer>(entity, renderLayer);
    registry.emplace<Damageable>(entity);
    registry.emplace<PlayerAffiliation>(entity);
    registry.emplace<TornadoTag>(entity);
}

b2BodyId TornadoCommand::CreateBody(entt::entity entity, Scene* scene, b2Vec2 position, b2Vec2 velocity)
{
    b2WorldId worldId = scene->GetWorld();
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    bodyDef.linearVelocity = velocity;
    bodyDef.fixedRotation = false;
    bodyDef.enableSleep = true;
    bodyDef.angularDamping = 0.05f;
    bodyDef.linearDamping = 0.05f;
    bodyDef.gravityScale = 0.f;
    bodyDef.fixedRotation = true;

    b2BodyId bodyId = b2CreateBody(worldId, &bodyDef);
    assert(b2Body_IsValid(bodyId));

    // Shape
    b2Polygon box = b2MakeBox(0.5f, 1.0f);


    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.filter.categoryBits = CATEGORY_PROJECTILE;
    shapeDef.filter.maskBits = CATEGORY_TERRAIN | CATEGORY_ALL_TEAMS;
    shapeDef.isSensor = true; // on met la tornade en sensor 
    shapeDef.enableSensorEvents = true; // détection des hits etc

    b2ShapeId shapeId = b2CreatePolygonShape(bodyId, &shapeDef, &box);

    return bodyId;
}

void TornadoSystem::OnFixedUpdate(EntityCommandBuffer& ecb)
{
    b2WorldId worldId = m_scene->GetWorld();
    b2SensorEvents sensorEvents = b2World_GetSensorEvents(worldId);

    for (int i = 0; i < sensorEvents.beginCount; i++)
    {
        

        b2SensorBeginTouchEvent* beginEvent = sensorEvents.beginEvents + i;
        entt::entity sensorEntity = RigidbodyUtils::GetEntity(beginEvent->sensorShapeId);
        entt::entity visitorEntity = RigidbodyUtils::GetEntity(beginEvent->visitorShapeId);

        if (m_registry.valid(sensorEntity) == false) continue;
        if (m_registry.valid(visitorEntity) == false) continue;

        if (m_registry.all_of<TornadoTag>(sensorEntity) == false) continue;
        
        if (m_registry.all_of<Damageable>(visitorEntity)) {
          
            m_registry.get<Damageable>(visitorEntity).cumulativeDamage.amount += 7.f;
        }
        // Dès que ton tornado touche quelque chose, tu le détruis
        ecb.DestroyEntity(sensorEntity);
       
    }
}

void TornadoSystem::OnUpdate(EntityCommandBuffer& ecb)
{
    // Bonus : Utilisez cette fonction pour déclencher l'attaque et les particules
    // à la fin de l'anim ITEM::BOMB_DANGER
}

void TornadoSystem::EmitParticles(b2Vec2 position)
{
    // Bonus : Ajoutez un effet d'explosion + des particules
}
