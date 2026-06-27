#include "types.h"
#include <Arduino.h>

void decodeNepFrame(NepFrame* frame, NepData* data) {
  auto serial = le32dec(&frame->serial);
  snprintf(data->serial, sizeof(data->serial), "%08X", serial);

  data->currentPower = le16dec(&frame->currentPower1) / 78.6;
  data->voltageDC = le16dec(&frame->voltageDC) / 200.0;
  data->temperature = le16dec(&frame->temperature) / tempA + tempB;
  data->energy = le16dec(&frame->energy) / 4.53;
  data->freqAC = le16dec(&frame->freqAC) / 256.0;
  data->voltageAC = le16dec(&frame->voltageAC) / 17.45;

  uint8_t checkSum = 0;
  uint8_t checkXor = 0;
  uint8_t* rawFrame = (uint8_t*)frame;
  for (int x = 1; x < sizeof(NepFrame) - 2; x++) {
    checkSum += rawFrame[x];
    checkXor ^= rawFrame[x];
  }
  data->checksumOk = checkSum == frame->checkSum && checkXor == frame->checkXor;
}
