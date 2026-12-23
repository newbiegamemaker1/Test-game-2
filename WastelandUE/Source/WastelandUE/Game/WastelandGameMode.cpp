#include "WastelandGameMode.h"
#include "Player/WastelandCharacter.h"
AWastelandGameMode::AWastelandGameMode()
{
    DefaultPawnClass = AWastelandCharacter::StaticClass();
}