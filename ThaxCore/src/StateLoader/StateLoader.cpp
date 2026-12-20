#include "StateLoader.hpp"
#include "Precompiled.hpp"
#include "DMG/DMG.hpp"
#include "Miscellaneous/Cartridge.hpp"
#include "Miscellaneous/DMAController.hpp"

namespace dmg
{
    StateLoader::StateLoader(DMG& dmg, Cartridge& cartridge, DMAController& dma_controller)
        : m_dmg(dmg)
        , m_cartridge(cartridge)
        , m_dma_controller(dma_controller)
    {
    }
}
