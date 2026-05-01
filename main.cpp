#include <Evo.h>

EVOX1 evo;

OTAHandler ota(STA_MODE, "EvoX1-OTA", "NetworkSSID", "Networkpassword", "ArduinoOTAPassword");

EvoMotor motorL(M3, EV3MediumMotor, true);
EvoMotor motorR(M4, EV3MediumMotor, false);

void setup()
{
  evo.begin();
  motorL.begin();
  motorR.begin();

  int p = 10;
  int bp = 4000;
  int distance = 360 * 10;

  motorL.resetAngle();
  motorR.resetAngle();

  evo.clearDisplay();
  evo.writeToDisplay("Forwards", 0, 0, true, true);

  motorR.run(2000);
  motorL.run(2000);

  while (abs(motorL.getAngle()) < distance)
  {
    int leftAngle = motorL.getAngle();
    int rightAngle = motorR.getAngle();
    int leftSpeed = motorL.getSpeed();
    int rightSpeed = motorR.getSpeed();

    // only update text (NO String concatenation)
    evo.clearDisplay();
    evo.writeToDisplay(leftAngle, 0, 0);
    evo.writeToDisplay(rightAngle, 0, 8);
    evo.writeToDisplay(leftSpeed, 0, 16);
    evo.writeToDisplay(rightSpeed, 0, 24);
    evo.drawDisplay();

    motorR.run(bp + (leftAngle - rightAngle) * p);
    motorL.run(bp + (rightAngle - leftAngle) * p);

    delay(20);
  }

  motorL.stop();
  motorR.stop();
}

void loop() {}
