#include "billi/manager/manager.hpp"
namespace billi::motion {
protocol::ManagerId Manager::id() const noexcept { return protocol::ManagerId::Motion; }
const char* Manager::capability() const noexcept { return "Bounded display-independent emotion and animation state"; }
bool Manager::set_emotion(Emotion e,std::uint8_t intensity,std::uint32_t now) noexcept {
 if(static_cast<std::uint8_t>(e)>static_cast<std::uint8_t>(Emotion::Alert)) return false;
 state_.emotion=e; state_.intensity=intensity>100?100:intensity; state_.changed_at_ms=now; state_.animation_phase_ms=0;
 state_.animation_enabled=(e!=Emotion::Neutral && state_.intensity!=0); return true;
}
void Manager::stop_animation() noexcept { state_.animation_enabled=false; state_.animation_phase_ms=0; }
void Manager::tick(std::uint32_t now) noexcept { tick_=now; if(state_.animation_enabled) state_.animation_phase_ms=now-state_.changed_at_ms; }
std::uint8_t Manager::animation_value() const noexcept {
 if(!state_.animation_enabled) return state_.intensity;
 const std::uint32_t p=(state_.animation_phase_ms/250U)%4U;
 const std::uint8_t d=static_cast<std::uint8_t>(p<2?p:4-p);
 return state_.intensity>d*8U?static_cast<std::uint8_t>(state_.intensity-d*8U):0;
}
protocol::Status Manager::handle(const protocol::Message& in,protocol::Message& out) noexcept {
 if(!protocol::valid_message(in)||in.header.destination!=id()) return protocol::Status::Invalid;
 if(in.header.type==protocol::MessageType::SafetyVeto||in.header.priority==protocol::Priority::Emergency){stop_animation();return protocol::Status::Rejected;}
 if(in.header.type!=protocol::MessageType::Request||in.header.payload_size<1) return protocol::Status::Invalid;
 const auto cmd=static_cast<Command>(in.payload[0]);
 if(cmd==Command::SetEmotion){if(in.header.payload_size<3||!set_emotion(static_cast<Emotion>(in.payload[1]),in.payload[2],in.header.timestamp_ms))return protocol::Status::Invalid;}
 else if(cmd==Command::StopAnimation) stop_animation();
 else if(cmd!=Command::GetState) return protocol::Status::Unsupported;
 out={}; out.header=in.header; out.header.source=id(); out.header.destination=in.header.source; out.header.type=protocol::MessageType::Response; out.header.payload_size=4;
 out.payload[0]=static_cast<std::uint8_t>(state_.emotion); out.payload[1]=state_.intensity; out.payload[2]=state_.animation_enabled?1:0; out.payload[3]=animation_value();
 return protocol::Status::Ok;
}
}
