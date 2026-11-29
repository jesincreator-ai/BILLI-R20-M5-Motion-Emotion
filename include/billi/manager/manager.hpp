#pragma once
#include <cstdint>
#include "billi/protocol/manager.hpp"
#include "billi/protocol/message.hpp"
namespace billi::motion {
enum class Emotion : std::uint8_t { Neutral=0, Happy=1, Sad=2, Curious=3, Sleepy=4, Alert=5 };
enum class Command : std::uint8_t { SetEmotion=1, GetState=2, StopAnimation=3 };
struct State { Emotion emotion{Emotion::Neutral}; std::uint8_t intensity{0}; bool animation_enabled{false}; std::uint32_t changed_at_ms{0}; std::uint32_t animation_phase_ms{0}; };
class Manager final : public protocol::IManager {
 public:
  protocol::ManagerId id() const noexcept override;
  protocol::Status handle(const protocol::Message&, protocol::Message&) noexcept override;
  void tick(std::uint32_t now_ms) noexcept override;
  const char* capability() const noexcept;
  bool set_emotion(Emotion emotion, std::uint8_t intensity, std::uint32_t now_ms) noexcept;
  void stop_animation() noexcept;
  const State& state() const noexcept { return state_; }
  std::uint8_t animation_value() const noexcept;
 private: State state_{}; std::uint32_t tick_{0};
};
}
