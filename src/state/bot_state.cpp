#include "bot_state.h"

#include <random>

BotSessionState::BotSessionState(const BotConfigStructData& config) {
  config_ = config;

  start_time_ = std::time(nullptr);

  presence = {{PresenceStatus::Idle, ActivityType::Watching, "you..."},
              {PresenceStatus::Idle, ActivityType::Competing, "lomba turu"},
              {PresenceStatus::Idle, ActivityType::Listening, "your scream"},
              {PresenceStatus::Idle, ActivityType::Streaming, "onlyAirConditioner"},

              {PresenceStatus::Idle, ActivityType::Watching, "the world is ending"},
              {PresenceStatus::Idle, ActivityType::Competing, "gooning tournament"},
              {PresenceStatus::Idle, ActivityType::Listening, "burning pc"},
              {PresenceStatus::Idle, ActivityType::Streaming, "a"}};
}

const std::string& BotSessionState::GetBotToken() const {
  return config_.bot_token;
}

const std::string& BotSessionState::GetAIToken() const {
  return config_.ai_token;
}

const std::string& BotSessionState::GetOwnerID() const {
  return config_.owner_id;
}

const std::string& BotSessionState::GetBotVersion() const {
  return config_.version;
}

const PresenceData& BotSessionState::GetPresence() const {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(0, presence.size() - 1);

  return presence[dist(gen)];
}
