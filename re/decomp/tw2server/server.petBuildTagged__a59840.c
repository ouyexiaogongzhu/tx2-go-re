
void func_a59840(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar1 = 0;
  if (tx2_internal_config_PetOwnerID != '\0') {
    uVar1 = param_2;
  }
  func_8117c0(uVar1,*(undefined8 *)(param_1 + 0xa8),*(undefined8 *)(param_1 + 0xb0),
              *(undefined8 *)(param_1 + 0xb8),*(undefined8 *)(param_1 + 0xc0),
              *(undefined8 *)(param_1 + 0xa0),*(undefined4 *)(param_1 + 0x90),
              *(undefined4 *)(param_1 + 0x94),*(undefined8 *)(param_1 + 0x28),
              (short)*(undefined8 *)(param_1 + 0x28));
  return;
}

