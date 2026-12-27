#include "nu2api_nusound_types.h"

#include "nu2api/numath/nuvec.h"
#include "nu2api/numath/nuvu0.h"

NuSoundEffectDoppler::NuSoundEffectDoppler()
    : NuSoundEffect(EffectType::DOPPLER, EffectProcessStage::ZERO), speed_of_sound(343.0f), velocity_scale(1.0f),
      listeners(NULL) {
}

void NuSoundEffectDoppler::ProcessVoice(NuSoundVoice *voice, float) {
    if (!enabled || listeners == NULL || voice->GetPosition() == NULL) {
        return;
    }

    NuSoundListener *listener = NuSoundSystem::GetNearestRealListener(*listeners, *voice->GetPosition());
    if (listener == NULL || listener->GetFocusPosition() == NULL || voice->GetPosition() == NULL) {
        return;
    }

    const VuVec *voice_velocity = voice->GetVelocity();
    const VuVec *listener_velocity = listener->GetVelocity();
    const VuVec *voice_position = voice->GetPosition();
    const VuVec *listener_position = listener->GetFocusPosition();

    NUVECVU0 direction;
    direction.vec.x = listener_position->x - voice_position->x;
    direction.vec.y = listener_position->y - voice_position->y;
    direction.vec.z = listener_position->z - voice_position->z;
    NuVecNorm(&direction.vec, &direction.vec);

    f32 listener_speed = listener_velocity->x * direction.vec.x + listener_velocity->y * direction.vec.y +
                         listener_velocity->z * direction.vec.z;
    f32 voice_speed =
        voice_velocity->x * direction.vec.x + voice_velocity->y * direction.vec.y + voice_velocity->z * direction.vec.z;
    pitch_mix = (speed_of_sound - listener_speed * velocity_scale) / (speed_of_sound - voice_speed * velocity_scale);
}

void NuSoundEffectDoppler::SetParameters(float speed, float scale,
                                         NuEList<NuSoundListener, DefaultElist> const *listener_list) {
    speed_of_sound = speed;
    velocity_scale = scale;
    listeners = listener_list;
}

NuSoundEffectDoppler::~NuSoundEffectDoppler() {
}
