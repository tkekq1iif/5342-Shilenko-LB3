#ifndef ROBOT_H_
#define ROBOT_H_

#include <memory>
#include <string>
#include <vector>

class Ability;
class Status;

enum class Team {
	kPlayer,
	kEnemy,
};

class Robot {
public:
	static constexpr int kNoAbility = -1;

	Robot(const std::string& name, Team team, int max_health, int attack_power, int max_energy);

	const std::string& GetName() const;
	Team GetTeam() const;
	int GetHealth() const;
	int GetMaxHealth() const;
	int GetAttackPower() const;
	int GetHealPower() const;
	int GetEnergy() const;
	int GetMaxEnergy() const;
	int GetExperience() const;
	int GetExperienceToNextRank() const;
	int GetRank() const;
	int GetUnspentRankRewards() const;
	const std::vector<std::shared_ptr<Ability>>& GetAbilities() const;
	const std::vector<std::shared_ptr<Status>>& GetStatuses() const;

	bool IsAlive() const;
	bool IsAllyOf(const Robot& other) const;

	void SetMaxHealth(int max_health);
	void SetAttackPower(int attack_power);
	void SetMaxEnergy(int max_energy);
	bool Restore(int health, int energy, int rank, int experience, int unspent_rank_rewards);

	// урон сначала проходит через статусы (щит может его погасить)
	void TakeDamage(int amount);
	void DealDamage(Robot& target, int amount);
	void RestoreHealth(int amount);
	bool TrySpendEnergy(int amount);
	void RestoreEnergy(int amount);
	void GainExperience(int amount);
	bool SpendRankReward();

	bool AddAbility(const std::shared_ptr<Ability>& ability);
	int FindAbilityIndex(const Ability& like) const;
	// улучшает способность того же класса, если она есть, иначе добавляет эту
	void AddOrUpgradeAbility(const std::shared_ptr<Ability>& ability);

	// статус сливается с уже имеющимся того же класса (решает MergeWith), иначе добавляется.
	bool AddStatus(const std::shared_ptr<Status>& status);
	void ClearStatuses();
	bool CanMove() const;
	bool TryBlockAbility();
	void EndTurn();

	void InteractWith(Robot& other);

private: 
	void Heal(Robot& ally);
	void RankUp();
	void RemoveExpiredStatuses();

	static constexpr int kKillExperienceBonus = 10;
	static constexpr int kHealthPerRank = 5;
	static constexpr int kAttackPerRank = 2;
	static constexpr int kEnergyPerRank = 1;
	static constexpr int kExperiencePerRank = 10;

	std::string name_;
	Team team_;
	int health_ = 0;
	int max_health_ = 0;
	int attack_power_ = 0;
	int energy_ = 0;
	int max_energy_ = 0;
	int experience_ = 0;
	int rank_ = 1;
	int unspent_rank_rewards_ = 0;
	std::vector<std::shared_ptr<Ability>> abilities_;
	std::vector<std::shared_ptr<Status>> statuses_;
};

#endif
