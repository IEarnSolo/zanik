#pragma once

#include <string_view>

namespace DomEngine::StorageCompatibilityPolicy {

inline constexpr std::string_view LegacyCandidateSha =
    "b5017cf67bc6127dbec443e00fed1f818e82afd5d6d17f912d959a1dd87d5687";
inline constexpr std::string_view PreviousReviewedSha =
    "45cd13cf24658153f4c53777816ffa38ac893a471ebdf5d9c9768f7e4e74c966";
inline constexpr std::string_view CurrentReviewedSha =
    "a350b998ea38955345619b7adde31aa9e29db629e9e9aa32287013957eb41901";
inline constexpr std::string_view LatestReviewedSha =
    "1b779665120e8d0df8c5d481969cdb2d1a4df52441cd5569ad2309ec62da1d26";
inline constexpr std::string_view CandidateSha =
    "c99c61b1d85938e928863f5f3bfc4946d92b8474f20e9eda45afc0f20c6f5679";
inline constexpr std::string_view NewCandidateSha =
    "30fd75dbf849802d629a90dbba6340c19665ebfc0a845784fafa7f83e84f4ddf";
inline constexpr std::string_view UpdatedCandidateSha =
    "cb738bf78b3cc184c255882868f978c58e849d0a47b89e29634948315870b064";
inline constexpr std::string_view PreviousCandidateSha =
    "248e13b8f37f052e3591a726c78ee6bc79c2a6df5d22825c11782cd9c950ae11";

inline bool IsProductionReviewed(std::string_view hash) {
    return hash == CandidateSha || hash == NewCandidateSha ||
           hash == "445f8b65047d208adb04a3cb03bc7706f069306d814172ae29caec16c15bec7e" ||
           hash == "ef39023c04e1bde785907e13b9b64d72600455f1633bbfe231f639d31d98cfac" ||
           hash == PreviousReviewedSha || hash == CurrentReviewedSha ||
           hash == LatestReviewedSha || hash == PreviousCandidateSha ||
           hash == UpdatedCandidateSha;
}

inline bool IsCandidateOnly(std::string_view hash) {
    return hash == LegacyCandidateSha;
}

} // namespace DomEngine::StorageCompatibilityPolicy
