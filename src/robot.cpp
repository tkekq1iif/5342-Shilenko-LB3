#include "robot.h"

#include <algorithm>
#include <typeinfo>

#include "ability.h"
#include "ability_blocker.h"
#include "damage_absorber.h"
#include "movement_blocker.h"
#include "status.h"
#include "turn_end_effect.h"

Robot::Robot(const std::string& name, Team team, int max_health, int attack_power, int max_energy)
	: name_(name), team_(team) {
	SetMaxHealth(max_health);
	SetAttackPower(attack_power);
	SetMaxEnergy(max_energy);
	health_ = max_health_;
	energy_ = max_energy_;
}

const std::string& Robot::GetName() const {
	return name_;
}

Team Robot::GetTeam() const {
	return team_;
}

int Robot::GetHealth() const {
	return health_;
}

int Robot::GetMaxHealth() const {
	return max_health_;
}

int Robot::GetAttackPower() const {
	return attack_power_;
}

int Robot::GetHealPower() const {
	return attack_power_ / 2 + 1;
}

int Robot::GetEnergy() const {
	return energy_;
}

int Robot::GetMaxEnergy() const {
	return max_energy_;
}

int Robot::GetExperience() const {
	return experience_;
}

int Robot::GetExperienceToNextRank() const {
	return rank_ * kExperiencePerRank;
}

int Robot::GetRank() const {
	return rank_;
}

int Robot::GetUnspentRankRewards() const {
	return unspent_rank_rewards_;
}

const std::vector<std::shared_ptr<Ability>>& Robot::GetAbilities() const {
	return abilities_;
}

const std::vector<std::shared_ptr<Status>>& Robot::GetStatuses() const {
	return statuses_;
}

bool Robot::IsAlive() const {
	return health_ > 0;
}

bool Robot::IsAllyOf(const Robot& other) const {
	return team_ == other.team_;
}

void Robot::SetMaxHealth(int max_health) {
	max_health_ = std::max(1, max_health);
	health_ = std::min(health_, max_health_);
}

void Robot::SetAttackPower(int attack_power) {
	attack_power_ = std::max(0, attack_power);
}

void Robot::SetMaxEnergy(int max_energy) {
	max_energy_ = std::max(1, max_energy);
	energy_ = std::min(energy_, max_energy_);
}

bool Robot::Restore(int health, int energy, int rank, int experience, int unspent_rank_rewards) {
	bool is_valid = health >= 0 && health <= max_health_ && energy >= 0 && energy <= max_energy_ && rank >= 1 &&
		experience >= 0 && experience < rank * kExperiencePerRank && unspent_rank_rewards >= 0;
	if (!is_valid) {
		return false;
	}
	health_ = health;
	energy_ = energy;
	rank_ = rank;
	experience_ = experience;
	unspent_rank_rewards_ = unspent_rank_rewards;
	return true;
}

void Robot::TakeDamage(int amount) {
	if (amount < 0) {
		return;
	}
	for (const std::shared_ptr<Status>& status : statuses_) {
		DamageAbsorber* absorber = dynamic_cast<DamageAbsorber*>(status.get());
		if (absorber != nullptr) {
			amount = absorber->AbsorbDamage(amount);
		}
	}
	RemoveExpiredStatuses();
	health_ = std::max(0, health_ - amount);
}

void Robot::DealDamage(Robot& target, int amount) {
	int health_before = target.GetHealth();
	target.TakeDamage(amount);
	int earned_experience = health_before - target.GetHealth(); 
	if (!target.IsAlive()) {
		earned_experience += kKillExperienceBonus;
	}
	GainExperience(earned_experience);
}

void Robot::RestoreHealth(int amount) {
	if (amount < 0) {
		return;
	}
	if (IsAlive()) {
		health_ = std::min(max_health_, health_ + amount);
	}
}

bool Robot::TrySpendEnergy(int amount) {
	if (amount < 0 || energy_ < amount) {
		return false;
	}
	energy_ -= amount;
	return true;
}

void Robot::RestoreEnergy(int amount) {
	if (amount < 0) {
		return;
	}
	energy_ = std::min(max_energy_, energy_ + amount);
}

void Robot::GainExperience(int amount) { // после rankUp() rank_ увеличивается, следующая планка выше
	if (amount < 0) {
		return;
	}
	experience_ += amount;
	while (experience_ >= GetExperienceToNextRank()) {
		experience_ -= GetExperienceToNextRank();
		RankUp();
	}
}

bool Robot::SpendRankReward() {
	if (unspent_rank_rewards_ <= 0) {
		return false;
	}
	--unspent_rank_rewards_;
	return true;
}

bool Robot::AddAbility(const std::shared_ptr<Ability>& ability) {
	if (ability == nullptr || FindAbilityIndex(*ability) != kNoAbility) {
		return false;
	}
	abilities_.push_back(ability);
	return true;
}

int Robot::FindAbilityIndex(const Ability& like) const {
	for (int index = 0; index < static_cast<int>(abilities_.size()); ++index) {
		const Ability& ability = *abilities_[index]; 
		if (typeid(ability) == typeid(like)) {
			return index;
		}
	}
	return kNoAbility;
}

void Robot::AddOrUpgradeAbility(const std::shared_ptr<Ability>& ability) {
	if (ability == nullptr) {
		return;
	}
	int index = FindAbilityIndex(*ability);
	if (index == kNoAbility) {
		AddAbility(ability);
	} else {
		abilities_[index]->Upgrade();
	}
}

bool Robot::AddStatus(const std::shared_ptr<Status>& status) {
	if (status == nullptr || status->IsExpired()) {
		return false;
	}
	for (const std::shared_ptr<Status>& existing : statuses_) {
		if (existing->MergeWith(*status)) {
			return true;
		}
	}
	statuses_.push_back(status);
	return true;
}

void Robot::ClearStatuses() {
	statuses_.clear();
}

bool Robot::CanMove() const {
	for (const std::shared_ptr<Status>& status : statuses_) {
		const MovementBlocker* blocker = dynamic_cast<const MovementBlocker*>(status.get());
		if (blocker != nullptr && blocker->BlocksMovement()) {
			return false;
		}
	}
	return true;
}

bool Robot::TryBlockAbility() {
	for (const std::shared_ptr<Status>& status : statuses_) {
		AbilityBlocker* blocker = dynamic_cast<AbilityBlocker*>(status.get());
		if (blocker != nullptr && blocker->TryBlockAbility()) {
			RemoveExpiredStatuses(); // сразу выходим, поэтому итератор после удаления не используется
			return true;
		}
	}
	return false;
}

void Robot::EndTurn() {
	if (!IsAlive()) {
		return;
	}
	// идем по копии: TakeDamage внутри OnTurnEnd может удалить истекшие статусы из statuses_
	std::vector<std::shared_ptr<Status>> statuses_copy = statuses_;
	for (const std::shared_ptr<Status>& status : statuses_copy) {
		TurnEndEffect* effect = dynamic_cast<TurnEndEffect*>(status.get());
		if (effect != nullptr) {
			effect->OnTurnEnd(*this);
		}
	}
	RemoveExpiredStatuses();
}

void Robot::InteractWith(Robot& other) {
	if (IsAllyOf(other)) {
		Heal(other);
	} else {
		DealDamage(other, attack_power_);
	}
}

void Robot::Heal(Robot& ally) {
	int health_before = ally.GetHealth();
	ally.RestoreHealth(GetHealPower());
	GainExperience(ally.GetHealth() - health_before);
}

void Robot::RankUp() {
	++rank_;
	++unspent_rank_rewards_;
	SetMaxHealth(max_health_ + kHealthPerRank);
	SetAttackPower(attack_power_ + kAttackPerRank);
	SetMaxEnergy(max_energy_ + kEnergyPerRank);
	health_ = max_health_;
}

void Robot::RemoveExpiredStatuses() {
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
			[](const std::shared_ptr<Status>& status) { return status->IsExpired(); }),
		statuses_.end());
}
