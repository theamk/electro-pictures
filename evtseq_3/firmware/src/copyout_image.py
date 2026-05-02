Import("env")

env.AddPostAction("${PROGPATH}", Action("cp $TARGET ${TARGET.filebase}.${PIOENV}.hex"))
