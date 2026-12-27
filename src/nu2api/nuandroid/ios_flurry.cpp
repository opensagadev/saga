// Original translation unit reconstructed from the reference address map.
// The reference places NuIOS_RecordFlurryEvent in its own unit between the
// ios_device unit and Controllers.cpp: its two strings are that unit's .LC0
// and .LC1, and it has no constructor, so the file name is not recorded.

#include <GLES2/gl2.h>

#include "java/java.h"
#include "nu2api/nuandroid/ios_device.h"

extern "C" {
    void NuIOS_RecordFlurryEvent(char *event_name) {
        JNIEnv *env = NULL;
        if (g_javaVM->functions->GetEnv(g_javaVM, (void **)&env, JNI_VERSION_1_6) < 0) {
            return;
        }

        jclass activity_class = g_activityClass;
        jstring event = env->functions->NewStringUTF(env, event_name);
        jmethodID method =
            env->functions->GetStaticMethodID(env, activity_class, "FlurryEvent", "(Ljava/lang/String;)V");
        env->CallStaticVoidMethod(activity_class, method, event);
        env->functions->DeleteLocalRef(env, event);
    }
}
