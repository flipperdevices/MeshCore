#pragma once

#include <helpers/radiolib/CustomSX1262Wrapper.h>

#include "FlipperLoraModuleBoard.h"

/*
 * SX1262 wrapper for the Flipper LoRa Module.
 *
 * MeshCore hands the carrier to setParams() when the radio is configured (boot,
 * CLI change, profile switch), which is the only place the receive front-end
 * learns what band it has to listen on. Everything else stays with the stock
 * wrapper.
 */
class FlipperLoraModuleWrapper : public CustomSX1262Wrapper {
  FlipperLoraModuleBoard& _board;

public:
  FlipperLoraModuleWrapper(CustomSX1262& radio, FlipperLoraModuleBoard& board)
      : CustomSX1262Wrapper(radio, board), _board(board) { }

  void setParams(float freq, float bw, uint8_t sf, uint8_t cr) override {
    CustomSX1262Wrapper::setParams(freq, bw, sf, cr);
    _board.setCarrierFrequency(freq);
  }
};
