
using namespace geode::prelude;

// Interface for displaying coin stats //
class StatContainer : public CCNode {
  private:
    void init(float animationDelay, const char *sprite, bool isSpritesheet,
              const char *text, float spriteScale, float offsetX,
              float labelOffsetX);

  public:
    static StatContainer *create(float animationDelay, const char *sprite,
                                 bool isSpritesheet, const char *text,
                                 float spriteScale, float offsetX,
                                 float labelOffsetX);
};