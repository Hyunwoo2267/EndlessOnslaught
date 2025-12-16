#include "CPP_EnemyHealthBar.h"
#include "Components/ProgressBar.h"

void UCPP_EnemyHealthBar::UpdateHealthBar(float Percent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
	}
}