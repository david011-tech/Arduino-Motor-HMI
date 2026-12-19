// =============================================
// Arduino Uno - Node-RED HMI Motor Controller
// =============================================

const int motorPin = 9;

// Motor variables
bool motorRunning = false;
int speedSetpoint = 0;
int pwmOutput = 0;


void setup()
{
  // Configure PWM output
  pinMode(motorPin, OUTPUT);

  // Make sure motor starts OFF
  analogWrite(motorPin, 0);

  // Start serial communication with Node-RED
  Serial.begin(9600);

  delay(1000);

  // Tell Node-RED that Arduino is online
  Serial.println("READY");

  // Send initial motor information
  sendStatus();
}


void loop()
{
  // Check if Node-RED sent a command
  if (Serial.available() > 0)
  {
    String command = Serial.readStringUntil('\n');

    // Remove spaces/newline characters
    command.trim();


    // =========================================
    // START COMMAND
    // =========================================

    if (command == "START")
    {
      motorRunning = true;

      // Convert 0-100% into Arduino PWM 0-255
      pwmOutput = map(speedSetpoint, 0, 100, 0, 255);

      // Apply PWM
      analogWrite(motorPin, pwmOutput);

      // Send updated information to HMI
      sendStatus();
    }


    // =========================================
    // STOP COMMAND
    // =========================================

    else if (command == "STOP")
    {
      motorRunning = false;

      pwmOutput = 0;

      // Turn motor off
      analogWrite(motorPin, 0);

      // Send updated information to HMI
      sendStatus();
    }


    // =========================================
    // SPEED COMMAND
    // Example received:
    //
    // SPEED:45
    //
    // =========================================

    else if (command.startsWith("SPEED:"))
    {
      // Remove "SPEED:" and convert remainder to integer
      speedSetpoint = command.substring(6).toInt();

      // Prevent values outside 0-100%
      speedSetpoint = constrain(speedSetpoint, 0, 100);


      // Only change PWM output if motor is running
      if (motorRunning)
      {
        pwmOutput = map(speedSetpoint, 0, 100, 0, 255);

        analogWrite(motorPin, pwmOutput);
      }


      // Send updated information to HMI
      sendStatus();
    }
  }
}


// =============================================
// SEND MOTOR INFORMATION BACK TO NODE-RED
// =============================================

void sendStatus()
{
  // Motor status
  if (motorRunning)
  {
    Serial.println("STATUS:RUNNING");
  }
  else
  {
    Serial.println("STATUS:STOPPED");
  }


  // Speed setpoint
  Serial.print("SPEED:");
  Serial.println(speedSetpoint);


  // Actual PWM command
  Serial.print("PWM:");
  Serial.println(pwmOutput);
}