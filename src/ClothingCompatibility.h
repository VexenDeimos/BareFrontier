// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <atomic>
#include <cstddef>

// Versioned in-process contract. Both plugins are Windows x64 SFSE DLLs,
// with the same game ABI. Never pass ownership or C++ containers across it.
namespace RE { class TESObjectARMO; }
namespace BF::ClothingCompatibility
{
    using Classifier = bool (*)(RE::TESObjectARMO*, bool diagnostic) noexcept;
    using RegisterFunction = bool (*)(Classifier) noexcept;
    inline constexpr char kRegisterExport[] = "BareFrontier_RegisterClothingClassifierV1";
    inline constexpr std::size_t kDefaultLimit = 4;
    inline constexpr std::size_t kExtensionLimit = 16;

    // Capture once per inventory scan, so the count and classification use
    // the same policy. Without an extension the original BODY mask and
    // four-piece bound are unchanged.
    struct Policy
    {
        Classifier classifier = nullptr;
        [[nodiscard]] std::size_t MaxPieces() const noexcept {
            return classifier ? kExtensionLimit : kDefaultLimit;
        }
        [[nodiscard]] bool Eligible(RE::TESObjectARMO* armor, bool bodySlot,
                                    bool diagnostic) const noexcept {
            if (!armor) return false;
            return classifier ? classifier(armor, diagnostic) : bodySlot;
        }
    };

    class Registry
    {
    public:
        // SFSE plugins remain mapped for the game process. A single optional
        // provider may register once; duplicate registration by that same
        // provider is harmless. Another provider cannot silently replace it.
        bool Register(Classifier classifier) noexcept {
            if (!classifier) return false;
            Classifier expected = nullptr;
            return classifier_.compare_exchange_strong(expected, classifier) ||
                   expected == classifier;
        }
        [[nodiscard]] Policy Snapshot() const noexcept {
            return { classifier_.load() };
        }
    private:
        std::atomic<Classifier> classifier_{nullptr};
    };
}
