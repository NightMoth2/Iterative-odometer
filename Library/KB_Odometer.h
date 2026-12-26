#ifndef KB_Odometer_H
#define KB_Odometer_H

class KB_Odometer{

  private:

    int carry_index;
    int places_cnt;
    int digit_min_val;
    int digit_max_val;
    bool is_odometer_max_val_reached;

    int* Idx;
    //int* Digits;


  public:

    KB_Odometer();
    ~KB_Odometer();

    void setPlacesCnt(int cnt);
    void setDigitMinVal(int min_val);
    void setDigitMaxVal(int max_val);
    void initOdometer();

    int getDigit(int i);
    int getPlacesCnt();
    bool getIsMaxValReached();

    void incrementOdometer();
    void resetOfometer();

  
};


#endif
