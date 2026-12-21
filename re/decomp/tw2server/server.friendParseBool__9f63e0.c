
undefined1  [16] func_9f63e0(sdword *param_1,int param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  
  auVar1._1_7_ = (undefined7)((uint)param_1 >> 8);
  if ((((param_2 == 5) && ((char)*param_1 == '\0')) && (*(char *)((int)param_1 + 1) == '\0')) &&
     ((*(char *)((int)param_1 + 2) == '\0' && (*(char *)((int)param_1 + 3) == '\0')))) {
    auVar1[0] = (char)param_1[1] != '\0';
    auVar1._8_8_ = 1;
    return auVar1;
  }
  if (param_2 == 1) {
    auVar3._1_7_ = auVar1._1_7_;
    auVar3[0] = (char)*param_1 != '\0';
    auVar3._8_8_ = 1;
    return auVar3;
  }
  if (param_2 == 4) {
    auVar2._1_7_ = auVar1._1_7_;
    auVar2[0] = *param_1 != 0;
    auVar2._8_8_ = 1;
    return auVar2;
  }
  return ZEXT816(0);
}

