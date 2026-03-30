#include <Geode/binding/EffectGameObject.hpp>
#include <Geode/modify/GManager.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// class $modify(InstaCompletePlayLayer, PlayLayer) {
//     void onEnterTransitionDidFinish() {
//         PlayLayer::onEnterTransitionDidFinish();

//         if (!m_objects)
//             return;

//         int coinsCollected = 0;
//         for (int i = 0; i < m_objects->count(); ++i) {
//             auto obj = m_objects->objectAtIndex(i);
//             auto coin = geode::cast::typeinfo_cast<EffectGameObject *>(obj);

//             if (coin && (coin->m_objectID == 142 || coin->m_objectID == 1329)
//             &&
//                 ++coinsCollected <= 2) {
//                 log::info("collecting coin {}", coin->m_secretCoinID);
//                 pickupItem(coin);
//                 destroyObject(coin);
//             }
//         }

//         if (m_isPlatformer)
//             playPlatformerEndAnimationToPos({.0f, 105.f}, true);
//         else
//             playEndAnimationToPos({2.f, 2.f});
//         m_player1->playCompleteEffect(false, false);
//     }

//     void levelComplete() {
//         if (m_isPlatformer)
//             m_timePlayed = 10.0;
//         else
//             m_attemptTime = 10.0;

//         PlayLayer::levelComplete();
//     }
// };

// class $modify(NoSaveGManager, GManager) {
//     void save() {
//         log::info("Blocked save for {}", m_fileName);
//         m_saved = true; // optional
//         return;         // do not call GManager::save();
//     }
// };
