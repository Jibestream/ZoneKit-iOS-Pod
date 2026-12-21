//
//  JMapZone.h
//  JMapZone
//
//  Created by Aaron Wong on 2017-04-03.
//  Copyright © 2017 Jibestream. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <JMapControllerKit/JMapController.h>
#import <JMapRenderingKit/JMapRenderingKit.h>
#import "JMapZoneObject.h"
#import "JMapZoneCollection.h"
#import "JMapOffSetPolygonConfig.h"
#import "JMapZoneOutlineIndex.h"

/**
 *  The JMapZoneDelegate model.
 */
@protocol JMapZoneDelegate <NSObject>

@optional
/**
 *  Delegate method for zones entered by moving object
 *
 *  @param movingObject referenced moving object
 *  @param zones zones entered by moving object
 */
- (void) zonesEnteredByMovingObject:(nullable JMapMovingObject*)movingObject zones:(nonnull NSArray <JMapZoneObject *>*)zones;

/**
 *  Delegate method for zones exited by moving object
 *
 *  @param movingObject referenced moving object
 *  @param zones zones exited by moving object
 */
- (void) zonesExitedByMovingObject:(nullable JMapMovingObject*)movingObject zones:(nonnull NSArray <JMapZoneObject *>*)zones;

@end

/**
 *  The JMapZone model
 */
@interface JMapZone : NSObject

#pragma mark Zone Initialization

/**
 * Collection of all zones
 */
@property (nonatomic, strong, readonly, nullable) JMapZoneCollection *zones;

/**
 * The JMapZoneDelegate property
 */
@property (nonatomic, weak, nullable) id<JMapZoneDelegate> delegate;

/**
 *  Init With Controller : Contructor to create a JMapZone with controller
 *
 *  @param core JMapJCore being used in implmentation
 *  @param controller JMapController being used in implementation
 *
 *  @return newly created JMapZone object
 */
- (nonnull instancetype)initWithCore:(nonnull JMapJCore *)core andController:(nonnull JMapController *)controller;

/**
 *  Whether JMapZones created from now on start with zone outlines enabled. Existing JMapZones keep
 *  their setting. Lets an app turn outlines on once (from a feature flag, say) for every JMapZone
 *  it creates. Default NO.
 */
@property (class, nonatomic, assign) BOOL defaultZoneOutlinesEnabled;

/**
 *  Whether `getZones:` also loads the JACS zone outlines (`/zone/outlines`). When on, a zone JACS
 *  outlined on a map is drawn, bounded, labelled and hit-tested by its outlined parts there; every
 *  other zone keeps the waypoint hull, and if the outlines request fails every zone keeps it.
 *  Outlines are loaded once per venue. Turning this off drops the loaded outlines. Default:
 *  `defaultZoneOutlinesEnabled` at creation.
 */
@property (nonatomic, assign) BOOL zoneOutlinesEnabled;

/**
 *  Bumped by every successful `getZones:` and whenever zone outlines arrive or change after it, so
 *  hosts can key anything they cache from zone geometry (membership, label placements) on it.
 */
@property (atomic, assign, readonly) NSUInteger zoneDataVersion;

/**
 *  Get Zones
 *
 *  @param completionHandler returns error if error has occured with network request. With zone
 *         outlines enabled, the venue's first load waits up to 2.5 s for the outlines; outlines
 *         that arrive later are applied and announced through `onZoneOutlinesChange:`. An outlines
 *         failure is never reported here: zones keep the waypoint hull. It may run on the main
 *         queue (when the wait for outlines ends) or on the queue the core's network request
 *         answers on, so hop to the main queue before touching UI. It is not called if the
 *         JMapZone is released before the zones arrive; once they have arrived it is still called,
 *         even if the JMapZone is released while waiting for the outlines.
 */
- (void)getZones:(void(^ _Nonnull)(JMapError* _Nullable error))completionHandler;

/**
 *  Asks JACS for the zone outlines again, without reloading zones. Does nothing (and completes with
 *  no error) when outlines are off. Unlike `getZones:` it asks even within the back-off after a
 *  failed request; a failure keeps the outlines already loaded. Outlines that change are announced
 *  through `onZoneOutlinesChange:`.
 *
 *  @param completion Runs on the main queue with the request's error, if any.
 */
- (void)refreshZoneOutlines:(nullable void(^)(JMapError * _Nullable error))completion;

/**
 *  Calls `listener` on the main queue whenever zone outlines arrive or change after `getZones:` has
 *  stopped waiting for them (a slow first answer, or `refreshZoneOutlines:`), so the host can redraw
 *  zones and labels and rebuild anything it derived from zone membership. If the zones themselves
 *  are slower than the outlines wait, a listener can run before the `getZones:` completion.
 *
 *  @return A block that stops the listener; call it when the host is torn down.
 */
- (void (^ _Nonnull)(void))onZoneOutlinesChange:(void (^ _Nonnull)(JMapZone * _Nonnull zoneKit))listener
    NS_SWIFT_NAME(onZoneOutlinesChange(_:));

/**
 *  Whether a zone is drawn from JACS outlines on a map (outlines enabled and loaded, and at least
 *  one part of the zone outlined there).
 */
- (BOOL)isZoneOutlined:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map;

/**
 *  The exterior rings of a zone's outlined parts on a map, in map units, one per outline polygon;
 *  nil when the zone is not outlined there (see `getPolygonOfZone:onMap:` for the waypoint hull).
 */
- (nullable NSArray<NSArray<NSValue *> *> *)getOutlineRingsOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map;

/**
 *  The waypoint ids JACS counts as the zone's members on a map (its desks, across every part), or
 *  nil when JACS sent no outline for the zone there, in which case callers keep their own (hull)
 *  membership. Non-nil (possibly empty) means: use these ids plus the waypoints inside
 *  `getOutlineRingsOfZone:onMap:`.
 */
- (nullable NSArray<NSNumber *> *)getOutlineMemberWaypointIdsOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map;

#pragma mark Get With Zone Methods

/**
 *  Set Zones Interactivity
 *
 *  @param interactive BOOL used to set interactivity of all zones
 */
- (void)setZonesInteractivity:(BOOL)interactive;

/**
 *  Get Destinations In Zone
 *
 *  @param zone JMapZoneObject being used for searching
 *
 *  @return array of JMapDestination objects
 */
- (nonnull NSArray<JMapDestination *>*)getDestinationsInZone:(nonnull JMapZoneObject*)zone;

/**
 *  Get Waypoints In Zone
 *
 *  @param zone JMapZoneObject being used for searching
 *
 *  @return array of JMapWaypoint objects
 */
- (nonnull NSArray <JMapWaypoint *>*)getWaypointsInZone:(nonnull JMapZoneObject *)zone;

/**
 *  Get Amenities In Zone
 *
 *  @param zone JMapZoneObject being used for searching
 *
 *  @return array of created JMapAmenity objects
 */
- (nonnull NSArray<JMapAmenity*> *)getAmenitiesInZone:(nonnull JMapZoneObject *)zone;

/**
 *  Get Closest Waypoint In Zone To Point
 *
 *  @param zone JMapZoneObject being used for searching
 *
 *  @param point JMapPoint reference to search from
 *
 *  @param searchType Search types: Proximity/Grid. Defaults to Proximity.
 *
 *  @return a JMapWaypoint object or nil if zone does not contain waypoints
 */
- (nullable JMapWaypoint*)getClosestWaypointInZone:(nonnull JMapZoneObject *)zone toPoint:(nonnull JMapPoint*)point withSearchType:(nullable NSString *)searchType;

/**
 *  Get Centroid Of Zone
 *
 *  @param zone JMapZoneObject being used for getting the centroid
 *
 *  @param map JMapMap being used to getting centroid of zone on the map
 *
 *  @return CGPoint centroid of the zone
 */
- (CGPoint)getCentroidOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap*)map;

/**
 *  Get Bounds Of Zone. For a zone outlined on the map, the bounds of its outlined parts.
 *
 *  @param zone JMapZoneObject to retrieve the bound
 *  @param map JMapMap object to retrieve the bound
 *  @return rect bound of the zone
 */
- (CGRect)getBoundsOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map;

#pragma mark Zone Drawing

/**
 *  Highlight Units In Zone
 *
 *  @param zone JMapZoneObject being used to search for units
 */
- (void)highlightUnitsInZone:(nonnull JMapZoneObject *)zone withStyle:(nonnull JMapStyle*)style;

/**
 *  Get Polygon Of Zone: the waypoint hull, also for a zone outlined on the map (its drawn shapes
 *  are its outlined parts, see `getOutlineRingsOfZone:onMap:`).
 *
 *  @param zone JMapZoneObject to get polygon from
 *  @param map JMapMap object to get the polygon
 *  @return a polygon object of the zone
 */
- (nullable Polygon *)getPolygonOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map;

/**
 *  Get Polygon Of Zone With Offset
 *
 *  @param zone JMapZoneObject to get polygon from
 *  @param map JMapMap object to get the polygon
 *  @param offset offset value to expand the polygon (if > 0, expands outward from centroid)
 *  @return a polygon object of the zone
 */
- (nullable Polygon *)getPolygonOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map offset:(float)offset;

/**
 *  Draw Polygon Of Zone
 *
 *  @param zone JMapZoneObject to draw
 *  @param map JMapMap object to draw the polygon
 *  @param style optional JMapStyle object to set the styling of the zone on the map
 */
- (void)drawPolygonOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map withStyle:(nullable JMapStyle *)style;

/**
 *  Draw Polygon Of Zone With Offset
 *
 *  @param zone JMapZoneObject to draw
 *  @param map JMapMap object to draw the polygon
 *  @param style optional JMapStyle object to set the styling of the zone on the map
 *  @param offset offset value to expand the polygon (if > 0, expands outward from centroid). Not
 *         applied to a zone drawn from JACS outlines: those are final.
 */
- (void)drawPolygonOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map withStyle:(nullable JMapStyle *)style offset:(float)offset;

/**
 *  Draw Polygon Of Zone With Stroke Config
 *
 *  Draws an inner filled polygon (using style) and an outer stroke-only polygon (using strokeConfig).
 *  If strokeConfig is nil or offset <= 0, only draws the inner polygon (same as drawPolygonOfZone:onMap:withStyle:).
 *
 *  @param zone JMapZoneObject to draw
 *  @param map JMapMap object to draw the polygon
 *  @param style optional JMapStyle object to set the styling of the inner polygon on the map
 *  @param strokeConfig optional JMapOffSetPolygonConfig object to configure the outer polygon stroke (if nil or offset <= 0, only inner polygon is drawn)
 *
 *  A zone drawn from JACS outlines is not moved out: its outlined parts carry the stroke themselves,
 *  with square (miter) corners.
 */
- (void)drawPolygonOfZone:(nonnull JMapZoneObject *)zone onMap:(nonnull JMapMap *)map withStyle:(nullable JMapStyle *)style strokeConfig:(nullable JMapOffSetPolygonConfig *)strokeConfig;

/**
 *  Listener For Moving Object Animation Completion
 *
 *  @param notification NSNotification callback object
 */
- (void)receiveAnimationComplete:(nonnull NSNotification *)notification;

/**
 *  Method To Subscribe To Listening For Moving Object Animations
 *
 *  @param delegate JMapZoneDelegate passed in for triggering delegate callbacks
 */
- (void)watchMovingObjects:(nonnull id <JMapZoneDelegate>)delegate;

/**
 *  Method To Unsubscribe To Listening For Moving Object Animations
 */
- (void)unwatchMovingObjects;

/**
 *  Zone label placements for every zone with geometry on a map.
 *
 *  Placement is zone geometry — grouping a zone's waypoints by their CMS tag, classifying the
 *  group, and deriving an anchor, an orientation and the room the text has — so it belongs here,
 *  with the zone data and the polygon maths it depends on. What comes back is plain data: hand it
 *  to `JMapController.setZoneLabelPlacements:` and the SDK owns fitting, truncating, arbitrating
 *  and drawing. Do not create labels for zones yourself; a label the host draws is invisible to the
 *  arbitration that stops zone and unit labels colliding.
 *
 *  `setZoneLabelPlacements:` replaces the labels for the whole venue, so collect the placements for
 *  every map of the venue and pass them in one call; passing one map's result drops every other
 *  floor's labels. Returns an empty array until the zones have been loaded with `getZones:`.
 *
 *  @param map        The map to place on.
 *  @param fontFamily Font family for the labels, or nil for the system font.
 *  @param textColor  Text colour for the labels, or nil for the SDK's
 *                    `JMapLabelOptions.zoneTextColor`.
 *  @return Placements for this map, possibly several per zone when the CMS tags waypoint groups.
 */
- (nonnull NSArray<JMapZoneLabelPlacement *> *)getZoneLabelPlacementsOnMap:(nonnull JMapMap *)map
                                                                fontFamily:(nullable NSString *)fontFamily
                                                                 textColor:(nullable UIColor *)textColor
    NS_SWIFT_NAME(zoneLabelPlacements(onMap:fontFamily:textColor:));

@end
