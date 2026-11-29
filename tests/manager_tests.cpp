#include "billi/manager/manager.hpp"
int main(){using namespace billi;motion::Manager m;
 if(m.id()!=protocol::ManagerId::Motion)return 1;
 if(!m.set_emotion(motion::Emotion::Happy,80,100))return 2;
 if(m.state().emotion!=motion::Emotion::Happy||!m.state().animation_enabled)return 3;
 m.tick(600);if(m.state().animation_phase_ms!=500)return 4;
 protocol::Message in{},out{};in.header.source=protocol::ManagerId::Chief;in.header.destination=protocol::ManagerId::Motion;in.header.type=protocol::MessageType::Request;in.header.payload_size=3;
 in.payload[0]=static_cast<std::uint8_t>(motion::Command::SetEmotion);in.payload[1]=static_cast<std::uint8_t>(motion::Emotion::Curious);in.payload[2]=65;
 if(m.handle(in,out)!=protocol::Status::Ok)return 5;
 if(out.header.type!=protocol::MessageType::Response||out.payload[0]!=static_cast<std::uint8_t>(motion::Emotion::Curious))return 6;
 in.header.type=protocol::MessageType::SafetyVeto;if(m.handle(in,out)!=protocol::Status::Rejected||m.state().animation_enabled)return 7;
 if(m.set_emotion(static_cast<motion::Emotion>(99),50,700))return 8;return 0;}
