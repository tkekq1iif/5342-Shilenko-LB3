#ifndef CELL_STATUS_PLACER_H_
#define CELL_STATUS_PLACER_H_

class Field;
class RandomGenerator;
class StatusFactory;

class CellStatusPlacer {
public:
	CellStatusPlacer(RandomGenerator& random, StatusFactory& status_factory);

	// стены и клетки с роботами пропускаются, поэтому надо вызывать после расстановки роботов
	void Fill(Field& field, int status_percent);

private:
	int ChooseStatusCount(int status_percent);

	static constexpr int kMaxPercent = 100;

	RandomGenerator& random_;
	StatusFactory& status_factory_;
};

#endif
