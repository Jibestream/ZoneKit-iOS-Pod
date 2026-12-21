//
//  JMapZoneOutlineIndex.h
//  JMapZoneKit
//
//  Copyright © 2026 Jibestream. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 *  One outlined part of a zone on one map, from the JACS `/zone/outlines` response.
 */
@interface JMapZoneOutlinePart : NSObject

/** Label tag for this part's label, `#<partKey>`; unique within the zone on the map. */
@property (nonatomic, copy, readonly) NSString *labelTag;
/** Exterior rings in map units, one per polygon, each wound like the hull (as ensureClockwise) with no closing point. */
@property (nonatomic, copy, readonly) NSArray<NSArray<NSValue *> *> *rings;
/** Whether JACS gave this part a label anchor. */
@property (nonatomic, assign, readonly) BOOL hasLabelAnchor;
/** Label anchor in map units; meaningful only when `hasLabelAnchor`. */
@property (nonatomic, assign, readonly) CGPoint labelAnchor;
/** Bounding box of the rings, in map units. */
@property (nonatomic, assign, readonly) CGRect bounds;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 *  The outlines of every zone on every map, read from the JACS `/zone/outlines` response.
 *
 *  Only parts JACS marks as outlined and that have at least one usable exterior ring are drawn; a
 *  zone with none on a map keeps the waypoint hull there. Holes are not drawn yet, so only each
 *  polygon's exterior ring is read. A map JACS gave a `fallbackReason` is skipped, so its zones keep
 *  the hull.
 */
@interface JMapZoneOutlineIndex : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/** The JACS outline formats (`algoVersion`) this kit reads: "1" and "2". */
@property (class, nonatomic, copy, readonly) NSArray<NSString *> *supportedAlgoVersions;

/**
 *  Parses a `/zone/outlines` response.
 *
 *  @return The index, or nil when the response is not an outlines object, belongs to another venue,
 *          has an `algoVersion` this kit does not read, or holds no zone.
 */
+ (nullable instancetype)indexWithResponse:(nullable id)response venueId:(nullable NSNumber *)venueId;

/** Unique per parsed response, for keying anything cached from it. */
@property (nonatomic, copy, readonly) NSString *identifier;

/** Outlined parts of a zone on a map; empty when there are none. */
- (NSArray<JMapZoneOutlinePart *> *)partsForZoneId:(nullable NSNumber *)zoneId mapId:(nullable NSNumber *)mapId;

/**
 *  The waypoint ids JACS counts as the zone's members on a map (the union of every part's
 *  `memberWaypointIds`, outlined or not), or nil when JACS sent no outline for the zone there.
 */
- (nullable NSArray<NSNumber *> *)memberWaypointIdsForZoneId:(nullable NSNumber *)zoneId mapId:(nullable NSNumber *)mapId;

@end

NS_ASSUME_NONNULL_END
