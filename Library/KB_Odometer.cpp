#include "KB_Odometer.h"
#include <Arduino.h>

// Constructor
// -----------------------------------------------------------------------------------------------------------------------
KB_Odometer::KB_Odometer(){

  carry_index = 0;
  places_cnt = 0;
  digit_min_val = 0;
  digit_max_val = 0;
  is_odometer_max_val_reached = false;

  Idx = NULL;
  //Digits = NULL;

}

// Destructor
// -----------------------------------------------------------------------------------------------------------------------
KB_Odometer::~KB_Odometer(){

  delete[] Idx;
  //delete[] Digits;
  
}


// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::setPlacesCnt(int cnt){

  places_cnt = cnt;  
}


// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::setDigitMinVal(int min_val){

  digit_min_val = min_val;  
}


// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::setDigitMaxVal(int max_val){

  digit_max_val = max_val;  
}


// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::initOdometer(){

  Idx = new int[places_cnt];  
  //Digits = new int[places_cnt]; 

  for(int i = 0; i < places_cnt; i++){

    Idx[i] = 0;
    //Digits[i] = digit_min_val;
  }
}


// -----------------------------------------------------------------------------------------------------------------------
int KB_Odometer::getDigit(int i){

  return digit_min_val + Idx[i];
}


bool KB_Odometer::getIsMaxValReached(){

  return is_odometer_max_val_reached;
}

int KB_Odometer::getPlacesCnt(){

  return places_cnt;
}

// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::incrementOdometer(){

  
  carry_index = 0;
  
  while(carry_index < places_cnt){

    Idx[carry_index] = Idx[carry_index] + 1;

    if(Idx[carry_index] <= (digit_max_val - digit_min_val)){     // ???????????????
      // no further carry 
      break;
    }


    Idx[carry_index] = 0;
    carry_index++;
    
    if(carry_index == places_cnt){
      // all combinations generated
      is_odometer_max_val_reached = true;
      break;
    }    
  }

  
}


// -----------------------------------------------------------------------------------------------------------------------
void KB_Odometer::resetOfometer(){

  carry_index = 0;
  is_odometer_max_val_reached = false;

  for(int i = 0; i < places_cnt; i++){

    Idx[i] = 0;
    //Digits[i] = digit_min_val;
  }
  
}
